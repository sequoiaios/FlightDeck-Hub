# Feuille de route

## Phase 0 — Base de développement et première compilation

**Terminée sur PC :**

- Installer Visual Studio 2022, le SDK Core MSFS 2024 et .NET 10.
- Écrire le module WASM autonome de lecture SimConnect.
- Compiler le module en configuration Debug.
- Compiler le relais .NET et vérifier son endpoint HTTPS local.
- Documenter explicitement l'absence de tests en vol et Xbox.

## Phase 1 — Préparer le package MSFS

- Ajouter le module compilé à un projet package autonome MSFS 2024.
- Vérifier le manifeste, les chemins et la sortie avec le Package Tool officiel.
- Charger le package sur PC MSFS si un environnement de test devient disponible.
- Ne pas considérer le package installable sur Xbox avant le parcours de test autorisé.

## Phase 2 — Vérifier la chaîne Xbox → Windows

- Vérifier l'accès au Content Creator Portal et au parcours de test créateur.
- Utiliser la bibliothèque WASM de développement Xbox si elle est disponible pour le compte.
- Lancer le relais Windows sur le réseau local.
- Vérifier séparément le démarrage du module, le retour SimConnect, la validation du certificat TLS, l'accès réseau et le journal JSON Lines.
- Ne pas ouvrir de règle pare-feu plus large que nécessaire. Ne pas mettre en place de passerelle hébergée tant que l'impossibilité du trajet direct n'est pas démontrée.

## Phase 3 — Étendre l'acquisition

Après validation de l'altitude seulement :

- Ajouter les SimVars de vitesse, assiette, inclinaison, cap et vitesse verticale.
- Traiter proprement les données indisponibles.
- Examiner la disponibilité et les écarts de comportement sur avion léger, jet, hélicoptère et avion tiers.
- Comparer chaque résultat à une source réellement présente dans le simulateur.

## Phase 4 — Interface PFD / ND

- Construire une interface responsive iPad/Windows.
- Afficher uniquement les champs effectivement reçus et valides.
- Garder visibles les unités, la fraîcheur des données et l'état de connexion.
- Faire une revue de lisibilité et d'accessibilité.

## Phase 5 — Dossier partenaire et diffusion Marketplace

- Relire le code, la documentation, les captures et les métadonnées publiques.
- Vérifier les contraintes Xbox et Marketplace dans la version du SDK en vigueur.
- Soumettre une candidature au programme uniquement au nom du propriétaire du projet, et attendre toute décision officielle.
- Ne pas annoncer d'approbation, de compatibilité Xbox ou de publication Marketplace avant confirmation formelle.

Cette feuille de route décrit les étapes restantes. Elle ne constitue pas une évaluation ou un indicateur Microsoft.
