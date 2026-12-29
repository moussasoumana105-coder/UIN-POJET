# Journal de bord

## Semaine 1

### Membre 1 : domaine
- Travail réalisé :
  - classe de base abstraite `Ressource`, dont héritent `Laboratoire` et `Poste` ;
  - `Poste` avec son état (disponible, en panne, en maintenance) et les opérateurs `==` et `<<` ;
  - `Incident` (signalé, en cours, résolu) et `Parc`, qui regroupe laboratoires, postes et incidents ;
  - programme de vérification du domaine : 8 cas réussis sur 8.
- Difficultés :
  - garder les invariants à chaque ajout (identifiants non vides et uniques) ;
  - éviter que la copie d'une classe dérivée tronque l'objet.
- Décisions prises :
  - un identifiant de poste est unique dans tout le parc ;
  - signaler un incident met le poste en panne ; « en cours » le met en maintenance ; « résolu » le remet disponible.

