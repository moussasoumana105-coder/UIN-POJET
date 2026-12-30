# Journal de bord

## Semaine 1

### Membre 3 : persistance, application et livraison

- Travail réalisé :
  - sauvegarde et chargement du parc au format CSV, avec erreurs indiquant le fichier et la ligne ;
  - rapport d'inventaire, statistiques des incidents, export CSV lisible dans un tableur ;
  - menu en mode texte, `main.cpp`, `CMakeLists.txt` et `README.md` ;
  - programme de vérification : 9 cas réussis sur 9.

- Difficultés :
  - tester le menu sans clavier (flux d'entrée et de sortie passés en paramètre) ;
  - ne pas perdre l'ancien fichier si la sauvegarde échoue.

- Décisions prises :
  - tout est vérifié avant d'écrire le fichier ;
  - les caractères « ; » et « | » sont interdits dans les textes pour garantir l'aller-retour ;
  - codes de retour : 0 succès, 1 erreur, 2 saisie interrompue.

### Décisions d'équipe

- Persistance en CSV, sans bibliothèque externe.
- Matricules et identifiants d'enseignants gardés sous forme de texte, en attendant l'intégration du socle.
- Structure du dépôt : `include/`, `src/`, `app/`, `tests/`, `docs/`.
