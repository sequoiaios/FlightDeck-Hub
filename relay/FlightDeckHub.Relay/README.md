# FLIGHTDECK HUB — relais Windows

Ce service reçoit les échantillons d'altitude envoyés par le module WASM et écrit une ligne JSON par donnée reçue.

## État vérifié

- Projet .NET 10 compilé.
- Le relais a démarré en HTTPS sur le port 8443.
- `GET /health` a répondu HTTP 200 sur la boucle locale et sur l'adresse LAN du PC.
- Le test de la route PUT sans jeton a répondu HTTP 401.
- Aucune valeur d'altitude de test n'a été envoyée.
- Aucun échantillon réel provenant de MSFS n'a encore été reçu.

Le contrôle HTTPS local a été effectué avec la vérification du certificat désactivée. Le certificat de développement ASP.NET Core n'est pas un certificat dont la confiance par Xbox est établie. Le test ne valide donc ni la confiance TLS sur Xbox ni la connexion réseau depuis la console.

## Lancement local

Depuis le dossier `relay/FlightDeckHub.Relay` :

```powershell
dotnet run --no-launch-profile
```

Le service écoute en HTTPS sur le port 8443. La route `/health` ne demande pas de données de vol.

L'endpoint de télémétrie est `PUT /api/v1/telemetry/altitude`. Il exige l'en-tête `X-FlightDeck-Token` et accepte uniquement la variable `INDICATED ALTITUDE`, l'unité `feet` et une valeur numérique finie.

Au premier lancement, le service crée un jeton aléatoire sous `%LOCALAPPDATA%\FlightDeckHub\relay-token.txt`. Le journal JSON Lines est écrit sous `%LOCALAPPDATA%\FlightDeckHub\logs\telemetrie-altitude.jsonl`. Il horodate la réception sur Windows ; cet horodatage n'est pas présenté comme l'heure de simulation.

## Format de requête

```json
{
  "sequence": 1,
  "simVar": "INDICATED ALTITUDE",
  "unit": "feet",
  "value": 1234.5
}
```

Le champ `value` doit venir directement de SimConnect dans le module. Le serveur ne calcule pas d'altitude de remplacement.
