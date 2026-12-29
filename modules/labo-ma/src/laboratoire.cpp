#include "uincampus/laboratoires/laboratoire.hpp"

#include <algorithm>
#include <utility>

namespace uin::laboratoires {

Laboratoire::Laboratoire(std::string id, std::vector<std::string> logiciels)
    : Ressource{std::move(id)}, logiciels_{std::move(logiciels)} {}

bool Laboratoire::possede_logiciel(const std::string& nom) const {
    return std::ranges::find(logiciels_, nom) != logiciels_.end();
}

bool Laboratoire::contient_poste(const std::string& identifiant) const {
    return std::ranges::any_of(postes_, [&](const Poste& p) { return p.id() == identifiant; });
}

std::size_t Laboratoire::nombre_postes_disponibles() const {
    const auto n = std::ranges::count_if(postes_, [](const Poste& p) { return p.est_reservable(); });
    return static_cast<std::size_t>(n);
}

void Laboratoire::ajouter_poste(Poste poste) {
    if (contient_poste(poste.id())) {
        throw ErreurLaboratoire(uincampus::laboratoires::fmt_msg("Le poste {} existe déjà dans {}", poste.id(), id()));
    }
    postes_.push_back(std::move(poste));
}

const Poste& Laboratoire::poste(const std::string& identifiant) const {
    const auto it = std::ranges::find_if(postes_, [&](const Poste& p) { return p.id() == identifiant; });
    if (it == postes_.end()) {
        throw ErreurLaboratoire(uincampus::laboratoires::fmt_msg("Poste inconnu : {}", identifiant));
    }
    return *it;
}

Poste& Laboratoire::poste(const std::string& identifiant) {
    return const_cast<Poste&>(std::as_const(*this).poste(identifiant));
}

std::string Laboratoire::description() const {
    return uincampus::laboratoires::fmt_msg("Laboratoire {} ({} postes, {} disponibles)", id(), postes_.size(),
                       nombre_postes_disponibles());
}

}
