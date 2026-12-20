# Technologies et environnement

## Environnement présent sur le PC de développement

| Composant | Version / choix | Utilisation |
| --- | --- | --- |
| Windows | PC Windows | Relais et compilation WASM |
| Visual Studio Community | 2022, MSBuild 17.14.60 | Projet C++ WASM |
| MSFS 2024 SDK Core | 1.8.2 | Headers SimConnect et toolset MSFS 2024 |
| Clang / toolset MSFS2024 | Installé avec Visual Studio et le SDK | Compilation ciblée WebAssembly |
| .NET SDK | 10.0.405 | Service HTTPS du relais |
| ASP.NET Core / Kestrel | Inclus dans .NET 10 | Endpoint HTTPS |
| JSON Lines | Format de journal du relais | Un enregistrement par échantillon accepté |

## APIs du simulateur ciblées

- **SimConnect** : ouverture d'une connexion interne au simulateur, définition de la SimVar et demande périodique sur l'objet utilisateur.
- **SimVar** : INDICATED ALTITUDE, unité feet, type de transfert FLOAT64.
- **Network API WASM** : fsNetworkHttpRequestPut, HTTPS asynchrone, rappel de fin.

Le SDK documente ces APIs. Leur disponibilité dans un package de production Xbox et l'accès réseau effectif restent à confirmer par un test console.

## Interface externe prévue

PFD, ND, données de vol et adaptation iPad/Windows sont encore à concevoir. Le principe retenu est de n'afficher que les propriétés présentes et validées dans le contrat de données. Le site GitHub Pages préparé est un portfolio statique HTML/CSS et SVG, sans bibliothèque distante.

## Coûts

Aucun service payant, abonnement ou achat n'a été engagé pour le prototype décrit ici. Le programme partenaire Marketplace indique que l'inscription au programme est gratuite, mais qu'une candidature doit être approuvée. Les éventuels frais d'un domaine personnel ou d'autres services externes ne sont ni engagés ni inclus dans le projet.
