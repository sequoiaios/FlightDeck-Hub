# FLIGHTDECK HUB

**Prototype d'instrumentation externe pour Microsoft Flight Simulator 2024**

FlightDeck Hub explore une architecture permettant d'afficher sur Windows et iPad des données réellement lues dans MSFS 2024 sur Xbox Series S. Le premier jalon est limité à une donnée : INDICATED ALTITUDE.

> **État vérifié :** le module WASM compile sur Windows, le relais .NET compile et son endpoint HTTPS local répond. La lecture en vol et la transmission depuis Xbox n'ont pas encore été testées. Aucune altitude réelle de MSFS n'a encore été reçue par le relais.

## Présentation

Le projet sépare l'acquisition des données du simulateur, leur transport et leur affichage futur :

- **Module WASM autonome** : connexion SimConnect, lecture de INDICATED ALTITUDE en pieds et envoi HTTPS PUT.
- **Relais Windows** : service ASP.NET Core .NET 10 qui contrôle la requête et journalise les échantillons reçus en JSON Lines.
- **Interface externe prévue** : affichage PFD / ND dans un navigateur sur iPad et Windows. Cette interface n'est pas encore développée.

[![Schéma de l'architecture cible FlightDeck Hub](docs/assets/architecture.svg)](docs/architecture.md)

## Avancement vérifiable

| Élément | État | Portée du résultat |
| --- | --- | --- |
| Environnement C++ / WASM | Compilé | Build local avec le toolset MSFS 2024 |
| Relais Windows .NET 10 | Compilé | 0 avertissement, 0 erreur |
| Relais HTTPS local | Vérifié | /health HTTP 200 sur boucle locale et IP LAN depuis le PC |
| Authentification de l'endpoint | Vérifiée | PUT sans jeton refusé en HTTP 401 |
| Lecture SimConnect en vol | À tester | MSFS 2024 n'est pas installé sur le PC |
| Connexion directe Xbox → PC | À tester | Pas de package chargé ni de test sur Xbox |
| Interface PFD / ND | À concevoir | Aucun affichage final réalisé |

Le test HTTPS local a utilisé curl avec la validation du certificat désactivée. Il valide la réponse du service, pas la confiance du certificat par Xbox.

## Architecture envisagée

Le module WASM autonome évite de modifier individuellement les avions. Le chemin direct Xbox → PC reste l'hypothèse à vérifier. Le schéma distingue les composants compilés des étapes encore non testées.

![Schéma de l'architecture cible](docs/assets/architecture.svg)

## Captures

Le dossier [screenshots](screenshots/README.md) contient des captures authentiques de la page portfolio en rendu navigateur. Aucune capture de MSFS n'est incluse : aucun test en vol n'a été exécuté sur PC ou Xbox.

## Documentation

- [Architecture et flux de données](docs/architecture.md)
- [Technologies et environnement](docs/technologies.md)
- [Résultats et limites des tests](docs/validation.md)
- [Feuille de route](docs/roadmap.md)
- [Références officielles](docs/REFERENCES.md)
- [Portfolio web](docs/index.html)

## Compilation locale

### Relais Windows

Depuis relay/FlightDeckHub.Relay :

    dotnet build
    dotnet run --no-launch-profile

Le contrôle local est disponible à https://127.0.0.1:8443/health. Le service génère un jeton sous %LOCALAPPDATA%/FlightDeckHub/relay-token.txt et journalise les données valides sous %LOCALAPPDATA%/FlightDeckHub/logs/telemetrie-altitude.jsonl.

### Module WASM

Le fichier xbox/AltitudeModule/config/FlightDeckHubLocalConfig.example.h sert de modèle. Le copier sous le nom FlightDeckHubLocalConfig.h, puis remplacer les valeurs d'exemple par l'adresse LAN et le jeton locaux. Le fichier réel est ignoré par Git.

Depuis la racine du dépôt :

    & 'C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe' 'xbox\AltitudeModule\FlightDeckHubAltitude.vcxproj' /t:Rebuild /p:Configuration=Debug /p:Platform=MSFS /m

L'artefact local est écrit sous build/Debug et exclu du dépôt.

## Publication

Le point d'entrée index.html renvoie vers docs/index.html. GitHub Pages pourra publier depuis la racine du dépôt ; le dépôt public et la publication ne sont pas encore créés.

Le projet n'est pas partenaire Microsoft et n'est pas approuvé ou certifié par Microsoft. Aucun fichier de licence n'est défini à ce stade.

## Références de marque

Microsoft Flight Simulator, MSFS et Xbox sont des marques de leurs détenteurs respectifs. FLIGHTDECK HUB est un projet indépendant en phase de prototype.
