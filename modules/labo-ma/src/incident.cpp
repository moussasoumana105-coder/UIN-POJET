#include "uincampus/laboratoires/incident.hpp"

#include <array>

namespace uin::laboratoires {

std::string_view vers_texte(EtatIncident etat) noexcept {
    switch (etat) {
    case EtatIncident::signale:
        return "signale";
    case EtatIncident::en_cours:
        return "en_cours";
    case EtatIncident::resolu:
        return "resolu";
    }
    return "inconnu";
}

EtatIncident etat_incident_depuis_texte(std::string_view texte) {
    constexpr std::array etats{EtatIncident::signale, EtatIncident::en_cours, EtatIncident::resolu};
    for (const auto etat : etats) {
        if (vers_texte(etat) == texte) {
            return etat;
        }
    }
    throw ErreurLaboratoire(uincampus::laboratoires::fmt_msg("État d'incident inconnu : « {} »", texte));
}

Incident::Incident(int id, std::string poste_id, std::string description, EtatIncident etat)
    : id_{id}, poste_id_{std::move(poste_id)}, description_{std::move(description)}, etat_{etat} {
    if (id_ <= 0) {
        throw ErreurLaboratoire("Le numéro d'incident doit être strictement positif");
    }
    if (poste_id_.empty() || description_.empty()) {
        throw ErreurLaboratoire("Un incident doit avoir un poste et une description");
    }
}

void Incident::faire_avancer() {
    switch (etat_) {
    case EtatIncident::signale:
        etat_ = EtatIncident::en_cours;
        return;
    case EtatIncident::en_cours:
        etat_ = EtatIncident::resolu;
        return;
    case EtatIncident::resolu:
        break;
    }
    throw ErreurLaboratoire(uincampus::laboratoires::fmt_msg("L'incident {} est déjà résolu", id_));
}

bool operator==(const Incident& a, const Incident& b) {
    return a.id() == b.id() && a.poste_id() == b.poste_id() && a.description() == b.description() &&
           a.etat() == b.etat();
}

std::ostream& operator<<(std::ostream& sortie, EtatIncident etat) {
    return sortie << vers_texte(etat);
}

std::ostream& operator<<(std::ostream& sortie, const Incident& incident) {
    return sortie << uincampus::laboratoires::fmt_msg("Incident n°{} sur {} [{}] : {}", incident.id(), incident.poste_id(),
                                 vers_texte(incident.etat()), incident.description());
}

}
