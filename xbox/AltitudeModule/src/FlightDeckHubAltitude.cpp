#include <MSFS/MSFS.h>
#include <MSFS/MSFS_Network.h>
#include <MSFS/MSFS_WindowsTypes.h>
#include "SimConnect.h"
#include "../config/FlightDeckHubLocalConfig.h"
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>

namespace
{
constexpr SIMCONNECT_DATA_DEFINITION_ID kDefinitionAltitude = 1;
constexpr SIMCONNECT_DATA_REQUEST_ID kRequestAltitude = 1;

HANDLE g_simConnect = 0;
FsNetworkRequestId g_httpRequestId = 0;
bool g_httpRequestInFlight = false;
bool g_hasPendingSample = false;
unsigned long long g_sequence = 0;
unsigned long long g_pendingSequence = 0;
double g_pendingAltitudeFeet = 0.0;

char g_requestBody[256] = {};
char g_authorizationHeader[192] = {};
char g_contentTypeHeader[] = "Content-Type: application/json";
char* g_headers[] = {g_contentTypeHeader, g_authorizationHeader};
FsNetworkHttpRequestParam g_httpParameters = {};

void EnvoyerDernierEchantillon();

void CALLBACK RequeteHttpTerminee(
    FsNetworkRequestId requestId,
    int errorCode,
    void* userData)
{
    const int networkError = fsNetworkHttpRequestGetErrorCode(requestId);
    if (errorCode != 0 || networkError != 0)
    {
        std::printf(
            "FlightDeck Hub : erreur HTTPS callback=%d reseau=%d\n",
            errorCode,
            networkError);
    }

    g_httpRequestId = 0;
    g_httpRequestInFlight = false;
    EnvoyerDernierEchantillon();
}

void EnvoyerDernierEchantillon()
{
    if (!g_hasPendingSample || g_httpRequestInFlight)
    {
        return;
    }

    const int bodyLength = std::snprintf(
        g_requestBody,
        sizeof(g_requestBody),
        "{\"sequence\":%llu,\"simVar\":\"INDICATED ALTITUDE\",\"unit\":\"feet\",\"value\":%.6f}",
        g_pendingSequence,
        g_pendingAltitudeFeet);

    if (bodyLength <= 0 ||
        static_cast<std::size_t>(bodyLength) >= sizeof(g_requestBody))
    {
        g_hasPendingSample = false;
        std::printf("FlightDeck Hub : echantillon JSON trop long\n");
        return;
    }

    std::snprintf(
        g_authorizationHeader,
        sizeof(g_authorizationHeader),
        "X-FlightDeck-Token: %s",
        FLIGHTDECK_RELAY_TOKEN);

    g_httpParameters.postField = nullptr;
    g_httpParameters.headerOptions = g_headers;
    g_httpParameters.headerOptionsSize = 2;
    g_httpParameters.data = reinterpret_cast<unsigned char*>(g_requestBody);
    g_httpParameters.dataSize = static_cast<unsigned int>(bodyLength);

    g_hasPendingSample = false;
    g_httpRequestInFlight = true;
    g_httpRequestId = fsNetworkHttpRequestPut(
        FLIGHTDECK_RELAY_URL,
        &g_httpParameters,
        RequeteHttpTerminee,
        nullptr);

    if (g_httpRequestId == 0)
    {
        g_httpRequestInFlight = false;
        std::printf("FlightDeck Hub : requete HTTPS non creee\n");
    }
}

void TraiterEchantillonAltitude(double altitudeFeet)
{
    if (!std::isfinite(altitudeFeet))
    {
        return;
    }

    ++g_sequence;
    g_pendingSequence = g_sequence;
    g_pendingAltitudeFeet = altitudeFeet;
    g_hasPendingSample = true;
    EnvoyerDernierEchantillon();
}

void CALLBACK ReponseSimConnect(
    SIMCONNECT_RECV* data,
    DWORD dataSize,
    void* context)
{
    if (data == nullptr || data->dwID != SIMCONNECT_RECV_ID_SIMOBJECT_DATA)
    {
        return;
    }

    const auto* simObjectData =
        reinterpret_cast<const SIMCONNECT_RECV_SIMOBJECT_DATA*>(data);
    if (simObjectData->dwRequestID != kRequestAltitude ||
        simObjectData->dwDefineCount != 1)
    {
        return;
    }

    double altitudeFeet = 0.0;
    std::memcpy(&altitudeFeet, &simObjectData->dwData, sizeof(altitudeFeet));
    TraiterEchantillonAltitude(altitudeFeet);
}
}

extern "C" MSFS_CALLBACK void module_init(void)
{
    HRESULT result = SimConnect_Open(
        &g_simConnect,
        "FLIGHTDECK HUB Altitude",
        nullptr,
        0,
        0,
        0);
    if (result != 0)
    {
        std::printf("FlightDeck Hub : ouverture SimConnect impossible (%ld)\n", result);
        g_simConnect = 0;
        return;
    }

    result = SimConnect_AddToDataDefinition(
        g_simConnect,
        kDefinitionAltitude,
        "INDICATED ALTITUDE",
        "feet",
        SIMCONNECT_DATATYPE_FLOAT64,
        0.0f,
        SIMCONNECT_UNUSED);
    if (result != 0)
    {
        std::printf("FlightDeck Hub : definition SimVar impossible (%ld)\n", result);
        SimConnect_Close(g_simConnect);
        g_simConnect = 0;
        return;
    }

    result = SimConnect_RequestDataOnSimObject(
        g_simConnect,
        kRequestAltitude,
        kDefinitionAltitude,
        SIMCONNECT_OBJECT_ID_USER,
        SIMCONNECT_PERIOD_SECOND,
        0);
    if (result != 0)
    {
        std::printf("FlightDeck Hub : demande altitude impossible (%ld)\n", result);
        SimConnect_Close(g_simConnect);
        g_simConnect = 0;
        return;
    }

    result = SimConnect_CallDispatch(g_simConnect, ReponseSimConnect, nullptr);
    if (result != 0)
    {
        std::printf("FlightDeck Hub : activation SimConnect impossible (%ld)\n", result);
        SimConnect_Close(g_simConnect);
        g_simConnect = 0;
        return;
    }

    std::printf("FlightDeck Hub : lecture INDICATED ALTITUDE active\n");
}

extern "C" MSFS_CALLBACK void module_deinit(void)
{
    if (g_httpRequestId != 0)
    {
        fsNetworkHttpCancelRequest(g_httpRequestId);
        g_httpRequestId = 0;
    }

    if (g_simConnect != 0)
    {
        SimConnect_Close(g_simConnect);
        g_simConnect = 0;
    }
}
