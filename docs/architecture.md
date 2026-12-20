# Architecture technique

## But

Afficher sur un écran externe des valeurs réellement issues de Microsoft Flight Simulator 2024. Le premier jalon est limité à une donnée : INDICATED ALTITUDE, en pieds. Le schéma décrit l'architecture proposée ; il ne signifie pas que le parcours Xbox est déjà opérationnel.

## Chaîne de données proposée

1. **Simulateur et avion actif** — MSFS 2024 expose des variables de simulation. Le module cible l'objet utilisateur SimConnect, quel que soit l'avion chargé. La disponibilité et la pertinence de la variable doivent être vérifiées en vol et sur plusieurs appareils.
2. **Module WASM autonome** — module_init ouvre SimConnect, définit INDICATED ALTITUDE en feet avec le type FLOAT64, puis demande une valeur à la cadence d'une seconde. Le rappel SimConnect traite les réponses.
3. **Transport WASM HTTPS** — le module forme un JSON contenant la séquence, le nom de la SimVar, l'unité et la valeur reçue. Il envoie le dernier échantillon en attente avec fsNetworkHttpRequestPut. Une seule requête est maintenue en vol par ce prototype.
4. **Relais Windows** — l'endpoint PUT /api/v1/telemetry/altitude exige l'en-tête X-FlightDeck-Token, refuse les valeurs non finies ou les identifiants de variable/unité inattendus et écrit les requêtes acceptées en JSON Lines. L'heure enregistrée est l'heure de réception Windows.
5. **Interface externe prévue** — une application navigateur iPad/Windows pourra afficher les champs effectivement reçus. Aucun PFD/ND n'est encore construit et aucune valeur de substitution ne doit être affichée.

## Compatibilité et limites

- Le module est conçu comme WASM autonome pour ne pas dépendre d'un fichier propre à chaque avion. Le chargement effectif d'un package autonome sur Xbox n'a pas été vérifié.
- Le nom de variable et son unité sont documentés par le SDK. Cela ne garantit pas que chaque avion tiers fournisse un altimètre identique ou que tous les systèmes d'avion l'utilisent de la même façon.
- La Network API WASM documente HTTPS et les méthodes PUT. Elle indique une limite de trois requêtes actives partagée par les modules WASM ; le prototype n'en ouvre qu'une à la fois.
- Le certificat ASP.NET Core de développement utilisé localement n'est pas validé comme approuvé par Xbox. La vérification TLS du trajet console reste ouverte.
- Le relais a été joint depuis le PC sur son adresse LAN, mais aucun paquet venant d'une Xbox ne l'a atteint. Le pare-feu et le routeur n'ont pas été modifiés.

## Contrat de télémétrie

Exemple de structure prévue, **pas une mesure reçue** :

    {
      "sequence": 12,
      "simVar": "INDICATED ALTITUDE",
      "unit": "feet",
      "value": 0.0
    }

Le champ value doit provenir exclusivement de la réponse SimConnect. L'exemple ci-dessus est schématique et ne représente pas une altitude de test.

## Schéma

![Architecture cible](assets/architecture.svg)
