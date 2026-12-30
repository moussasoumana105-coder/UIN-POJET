# UIN-PROJET : Laboratoires et parc informatique (Sujet 9)

Application C++23 de gestion des laboratoires, des postes, des incidents et des réservations
(exigences LAB-01 à LAB-05).

## Équipe
- Membre 1 (Moussa): domaine (Ressource, Poste, Laboratoire, Incident, Parc)
- Membre 2 (Ismael): réservations, règles métier, programme de vérification
- Membre 3 (Anwar): persistance CSV, rapports, menu, CMake, documentation

## Compilation
    cmake -S . -B build -G Ninja
    cmake --build build

## Lancement
    build/uin-laboratoires [--donnees DOSSIER] [--aide] [--version]

Les données sont lues et écrites dans `parc.csv` et `reservations.csv` du dossier indiqué
(par défaut le dossier courant).

## Vérification
    build/verification
    build/verification_domaine
    build/verification_stockage

## Structure
- `include/uincampus/laboratoires/` : en-têtes du module
- `src/` : implémentations
- `app/` : programme principal
- `tests/` : programmes de vérification
- `docs/conception.md` : dossier de conception et diagramme de classes
