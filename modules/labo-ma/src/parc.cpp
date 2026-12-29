#include "uincampus/laboratoires/parc.hpp"

#include <algorithm>
#include <utility>

namespace uin::laboratoires {

Laboratoire& Parc::laboratoire_modifiable(const std::string& id) {
    const auto it = std::ranges::find_if(laboratoires_, [&](const Laboratoire& l) { return l.id() == id; });
    if (it == laboratoires_.end()) {
        throw ErreurLaboratoire(uincampus::laboratoires::fmt_msg("Laboratoire inconnu : {}", id));
    }
    return *it;
}

Poste& Parc::poste_modifiable(const std::string& id) {
    for (auto& labo : laboratoires_) {
        if (labo.contient_poste(id)) {
            return labo.poste(id);
        }
    }
    throw ErreurLaboratoire(uincampus::laboratoires::fmt_msg("Poste inconnu : {}", id));
}

bool Parc::poste_existe(const std::string& id) const {
    return std::ranges::any_of(laboratoires_, [&](const Laboratoire& l) { return l.contient_poste(id); });
}

void Parc::ajouter_laboratoire(Laboratoire laboratoire) {
    if (std::ranges::any_of(laboratoires_, [&](const Laboratoire& l) { return l.id() == laboratoire.id(); })) {
        throw ErreurLaboratoire(uincampus::laboratoires::fmt_msg("Le laboratoire {} existe déjà", laboratoire.id()));
    }
    laboratoires_.push_back(std::move(laboratoire));
}

void Parc::ajouter_poste(const std::string& laboratoire_id, Poste poste) {
    Laboratoire& labo = laboratoire_modifiable(laboratoire_id);
    if (poste_existe(poste.id())) {
        throw ErreurLaboratoire(uincampus::laboratoires::fmt_msg("Le poste {} existe déjà dans le parc", poste.id()));
    }
    labo.ajouter_poste(std::move(poste));
}

const Laboratoire& Parc::laboratoire(const std::string& id) const {
    return const_cast<Parc&>(*this).laboratoire_modifiable(id);
}

const Poste& Parc::poste(const std::string& id) const {
    return const_cast<Parc&>(*this).poste_modifiable(id);
}

void Parc::changer_etat_poste(const std::string& poste_id, EtatPoste etat) {
    poste_modifiable(poste_id).changer_etat(etat);
}

const Incident& Parc::signaler_incident(const std::string& poste_id, std::string description) {
    Poste& poste = poste_modifiable(poste_id);
    Incident incident{prochain_id_, poste_id, std::move(description)};
    const Incident& cree = incidents_.emplace_back(std::move(incident));
    poste.changer_etat(EtatPoste::en_panne);
    ++prochain_id_;
    return cree;
}

const Incident& Parc::faire_avancer_incident(int incident_id) {
    const auto it = std::ranges::find_if(incidents_, [&](const Incident& i) { return i.id() == incident_id; });
    if (it == incidents_.end()) {
        throw ErreurLaboratoire(uincampus::laboratoires::fmt_msg("Incident inconnu : {}", incident_id));
    }
    it->faire_avancer();
    Poste& poste = poste_modifiable(it->poste_id());
    if (it->etat() == EtatIncident::en_cours) {
        poste.changer_etat(EtatPoste::en_maintenance);
    } else {
        const bool autre_ouvert = std::ranges::any_of(incidents_, [&](const Incident& i) {
            return i.poste_id() == it->poste_id() && !i.est_resolu();
        });
        if (!autre_ouvert) {
            poste.changer_etat(EtatPoste::disponible);
        }
    }
    return *it;
}

void Parc::restaurer_incident(Incident incident) {
    static_cast<void>(poste(incident.poste_id()));
    if (std::ranges::any_of(incidents_, [&](const Incident& i) { return i.id() == incident.id(); })) {
        throw ErreurLaboratoire(uincampus::laboratoires::fmt_msg("L'incident {} existe déjà", incident.id()));
    }
    const int suivant = incident.id() + 1;
    incidents_.push_back(std::move(incident));
    prochain_id_ = std::max(prochain_id_, suivant);
}

}
