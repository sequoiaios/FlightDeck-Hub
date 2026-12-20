# Résultats de validation

Date de compilation et vérification locale documentées : 20 décembre 2026.

## Compilation du module WASM — PC

**Résultat : réussi.**

- Projet : xbox/AltitudeModule/FlightDeckHubAltitude.vcxproj
- Cible : Debug | MSFS
- Sortie : build/Debug/FlightDeckHubAltitude.wasm
- Le fichier produit a une signature WebAssembly 00 61 73 6D et une taille relevée de 103 785 octets.

Ce résultat valide le toolchain et la compilation du code. Il ne valide pas l'exécution du module, SimConnect en vol, la Network API en jeu ou le comportement sur Xbox.

## Compilation du relais — PC

**Résultat : réussi.** dotnet build --no-restore a terminé avec 0 avertissement et 0 erreur.

## HTTPS et validation de route — PC seulement

Le relais a été lancé sur le port 8443.

| Requête réelle effectuée | Résultat observé |
| --- | --- |
| GET https://127.0.0.1:8443/health | HTTP 200 |
| GET https://adresse-LAN-du-PC:8443/health | HTTP 200 |
| PUT /api/v1/telemetry/altitude sans jeton et sans valeur de vol | HTTP 401 |

Les commandes curl ont désactivé la validation du certificat pour ce contrôle local. Le certificat de développement a émis un avertissement ASP.NET Core signalant qu'il n'est pas approuvé. Le test ne valide donc pas la confiance TLS d'un client Xbox.

Aucune requête authentifiée contenant une altitude fictive n'a été envoyée. Aucun échantillon réel provenant de MSFS n'a été enregistré.

## Essais non réalisés

- Exécution du module dans MSFS 2024 sur PC : impossible à réaliser ici, MSFS n'est pas installé sur le PC.
- Chargement d'un package WASM dans le simulateur : non réalisé.
- Transmission Xbox Series S → PC : non testée.
- Test de certificat ou de pare-feu depuis Xbox : non réalisé.
- Interface iPad/Windows et instruments PFD/ND : non implémentés.

## Critère de réussite du prochain test

Le test sera réussi uniquement si une session MSFS réelle fournit une réponse SimConnect et si le relais Windows journalise la même séquence et la valeur reçue. Le résultat devra être vérifié sur le journal du relais, sans injecter de valeur manuelle.
