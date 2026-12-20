using System.Security.Cryptography;
using System.Text;
using System.Text.Json;

var builder = WebApplication.CreateBuilder(args);
var port = builder.Configuration.GetValue("Relay:Port", 8443);
var appDataDirectory = Path.Combine(
    Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),
    "FlightDeckHub");
var logDirectory = Path.Combine(appDataDirectory, "logs");
var tokenPath = Path.Combine(appDataDirectory, "relay-token.txt");
var logPath = Path.Combine(logDirectory, "telemetrie-altitude.jsonl");
var fileGate = new SemaphoreSlim(1, 1);
var jsonOptions = new JsonSerializerOptions
{
    PropertyNamingPolicy = JsonNamingPolicy.CamelCase
};

Directory.CreateDirectory(logDirectory);

if (!File.Exists(tokenPath) || string.IsNullOrWhiteSpace(await File.ReadAllTextAsync(tokenPath)))
{
    var generatedToken = Convert.ToHexString(RandomNumberGenerator.GetBytes(32)).ToLowerInvariant();
    await File.WriteAllTextAsync(tokenPath, generatedToken + Environment.NewLine, Encoding.UTF8);
}

var sharedToken = (await File.ReadAllTextAsync(tokenPath, Encoding.UTF8)).Trim();
if (sharedToken.Length < 32)
{
    throw new InvalidOperationException("Le jeton local doit contenir au moins 32 caractères.");
}

builder.WebHost.ConfigureKestrel(options =>
{
    options.ListenAnyIP(port, endpoint => endpoint.UseHttps());
});

var app = builder.Build();

app.MapGet("/health", () => Results.Ok(new { status = "prêt" }));

app.MapPut(
    "/api/v1/telemetry/altitude",
    async Task<IResult> (HttpRequest request, AltitudeSample? sample, CancellationToken cancellationToken) =>
    {
        var receivedToken = request.Headers["X-FlightDeck-Token"].ToString();
        var expectedBytes = Encoding.UTF8.GetBytes(sharedToken);
        var receivedBytes = Encoding.UTF8.GetBytes(receivedToken);
        if (receivedBytes.Length != expectedBytes.Length ||
            !CryptographicOperations.FixedTimeEquals(expectedBytes, receivedBytes))
        {
            return Results.Unauthorized();
        }

        if (sample is null ||
            sample.Sequence < 0 ||
            !string.Equals(sample.SimVar, "INDICATED ALTITUDE", StringComparison.Ordinal) ||
            !string.Equals(sample.Unit, "feet", StringComparison.OrdinalIgnoreCase) ||
            !double.IsFinite(sample.Value))
        {
            return Results.BadRequest(new { error = "Échantillon d'altitude invalide." });
        }

        var receivedAtUtc = DateTimeOffset.UtcNow;
        var entry = new LoggedAltitude(
            receivedAtUtc,
            sample.Sequence,
            sample.SimVar,
            sample.Unit,
            sample.Value);
        var jsonLine = JsonSerializer.Serialize(entry, jsonOptions);

        await fileGate.WaitAsync(cancellationToken);
        try
        {
            await File.AppendAllTextAsync(
                logPath,
                jsonLine + Environment.NewLine,
                Encoding.UTF8,
                cancellationToken);
        }
        finally
        {
            fileGate.Release();
        }

        app.Logger.LogInformation(
            "Altitude reçue : séquence {Sequence}, {Value} {Unit}, variable {SimVar}",
            sample.Sequence,
            sample.Value,
            sample.Unit,
            sample.SimVar);

        return Results.Accepted(
            value: new
            {
                sequence = sample.Sequence,
                receivedAtUtc
            });
    });

app.Logger.LogInformation("Relais HTTPS en écoute sur le port {Port}", port);
app.Logger.LogInformation("Journal local : {LogPath}", logPath);
app.Logger.LogInformation("Jeton local : {TokenPath}", tokenPath);
app.Run();

public sealed record AltitudeSample(long Sequence, string SimVar, string Unit, double Value);

public sealed record LoggedAltitude(
    DateTimeOffset ReceivedAtUtc,
    long Sequence,
    string SimVar,
    string Unit,
    double Value);

