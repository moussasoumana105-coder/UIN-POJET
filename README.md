# UIN-PROJET : Laboratoires et parc informatique (Sujet 9)

Application C++23 de gestion des laboratoires, des postes, des incidents et des réservations
(exigences LAB-01 à LAB-05).

## Équipe
- Membre 1 : domaine (Ressource, Poste, Laboratoire, Incident, Parc)
- Membre 2 : réservations, règles métier, programme de vérification
- Membre 3 : persistance CSV, rapports, menu, CMake, documentation

## Compilation
    cmake -S . -B build -G Ninja
    cmake --build build

## Lancement
    build/uin-laboratoires [--donnees DOSSIER] [--aide] [--version]

Les données sont lues et écrites dans `parc.csv`, `reservations.csv` et `personnes.csv` du dossier indiqué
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

## Socle UIN-Campus (créé par l'équipe)

Le socle minimal est dans `include/uincampus/` (`personne.hpp`, `etudiant.hpp`, `enseignant.hpp`,
`ue.hpp`, `annuaire.hpp`, `erreur.hpp`). Le module laboratoires **ne le modifie pas** : il le lie
uniquement par identifiant (matricule de l'étudiant, identifiant de l'enseignant, code de l'UE).
Les logiciels requis d'une réservation de laboratoire viennent de l'UE choisie (LAB-04).
Le menu permet d'ajouter étudiants, enseignants et UE (options 13 à 15) ; ils sont enregistrés
dans `personnes.csv`.
