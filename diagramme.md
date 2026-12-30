```mermaid
classDiagram
direction TB

class Ressource {
  <<abstract>>
  -string id
  +id() string
  +description() string*
  +est_reservable() bool*
}
class Laboratoire {
  -vector~string~ logiciels
  -vector~Poste~ postes
  +possede_logiciel(nom) bool
  +ajouter_poste(poste)
  +poste(id) Poste
  +nombre_postes_disponibles() size_t
}
class Poste {
  -EtatPoste etat
  -string caracteristiques
  -vector~string~ logiciels
  +changer_etat(etat)
  +est_en_panne() bool
}
class EtatPoste {
  <<enumeration>>
  disponible
  en_panne
  en_maintenance
}
class Incident {
  -int id
  -string poste_id
  -string description
  -EtatIncident etat
  +faire_avancer()
}
class EtatIncident {
  <<enumeration>>
  signale
  en_cours
  resolu
}
class Parc {
  -vector~Laboratoire~ laboratoires
  -vector~Incident~ incidents
  +ajouter_laboratoire(labo)
  +ajouter_poste(labo_id, poste)
  +changer_etat_poste(id, etat)
  +signaler_incident(poste_id, texte) Incident
  +faire_avancer_incident(id) Incident
}

class Creneau {
  <<objet valeur>>
  -sys_days jour
  -minutes debut
  -minutes fin
  +chevauche(autre) bool
  +semaine() int
}
class TypeRessource {
  <<enumeration>>
  laboratoire
  poste
}
class Reservation {
  -TypeRessource type
  -string ressource
  -string demandeur
  -Creneau creneau
}
class ServiceReservation {
  -size_t quota
  -vector~Reservation~ reservations
  +reserver_laboratoire(...) Reservation
  +reserver_poste(...) Reservation
  +conflit(...) optional~Reservation~
  +nombre_dans_la_semaine(...) size_t
}

class Menu {
  <<application>>
  +executer() int
}

class ErreurUIN {
  <<socle>>
}
class ErreurLaboratoire
class ErreurStockage
class ErreurReservation
class ConflitReservation
class QuotaDepasse
class PosteIndisponible
class LogicielsManquants

class Etudiant {
  <<socle>>
}
class Enseignant {
  <<socle>>
}
class UE {
  <<socle>>
}

Ressource <|-- Laboratoire
Ressource <|-- Poste
Laboratoire "1" *-- "0..*" Poste : contient
Poste --> EtatPoste
Incident --> EtatIncident
Incident ..> Poste : poste_id
Parc "1" *-- "0..*" Laboratoire
Parc "1" *-- "0..*" Incident

Reservation *-- Creneau
Reservation --> TypeRessource
ServiceReservation "1" o-- "0..*" Reservation
ServiceReservation ..> Laboratoire : réserve
ServiceReservation ..> Poste : réserve
Reservation ..> Etudiant : demandeur (matricule)
Reservation ..> Enseignant : demandeur (identifiant)
ServiceReservation ..> UE : séance de TP

Menu ..> Parc
Menu ..> ServiceReservation

ErreurUIN <|-- ErreurLaboratoire
ErreurUIN <|-- ErreurStockage
ErreurUIN <|-- ErreurReservation
ErreurReservation <|-- ConflitReservation
ErreurReservation <|-- QuotaDepasse
ErreurReservation <|-- PosteIndisponible
ErreurReservation <|-- LogicielsManquants
```