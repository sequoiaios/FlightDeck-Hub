# Module WASM autonome d'altitude

Ce module n'est attaché à aucun avion. Il ouvre SimConnect, ajoute la SimVar `INDICATED ALTITUDE` en pieds et demande une valeur de l'objet utilisateur toutes les secondes. Quand une réponse SimConnect arrive, le module envoie l'échantillon reçu par la Network API WASM avec une requête HTTPS PUT vers le relais Windows.

Une seule requête HTTPS est en vol à la fois. Si une nouvelle altitude arrive pendant ce temps, le module conserve le dernier échantillon reçu en attente. Il ne génère pas d'altitude de remplacement.

## Compilation

Le projet utilise le toolset `MSFS2024` du SDK Core 1.8.2. Depuis le dossier racine du projet :

```powershell
& 'C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe' 'xbox\AltitudeModule\FlightDeckHubAltitude.vcxproj' /t:Rebuild /p:Configuration=Debug /p:Platform=MSFS /m
```

L'artefact compilé se trouve dans `build\Debug\FlightDeckHubAltitude.wasm`.

## Configuration locale

Le fichier `config\FlightDeckHubLocalConfig.h` contient l'URL LAN du relais et le jeton d'authentification local. Il est ignoré par Git. L'adresse LAN peut changer. Ne pas publier ni partager ce fichier.

## Limites de validation

La compilation WASM a réussi sur Windows. Cela valide le code et le toolset au moment de la compilation uniquement. MSFS 2024 n'étant pas installé sur ce PC, aucun test SimConnect en vol n'a été réalisé. Le module n'a pas été empaqueté, lancé dans le simulateur, ni testé sur Xbox. Le certificat HTTPS de développement Windows n'est pas validé comme approuvé par Xbox.
