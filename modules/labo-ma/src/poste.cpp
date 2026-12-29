#include "uincampus/laboratoires/poste.hpp"

#include <algorithm>
#include <array>

namespace uin::laboratoires {

std::string_view vers_texte(EtatPoste etat) noexcept {
    switch (etat) {
    case EtatPoste::disponible:
        return "disponible";
    case EtatPoste::en_panne:
        return "en_panne";
    case EtatPoste::en_maintenance:
        return "en_maintenance";
    }
    return "inconnu";
}

EtatPoste etat_poste_depuis_texte(std::string_view texte) {
    constexpr std::array etats{EtatPoste::disponible, EtatPoste::en_panne, EtatPoste::en_maintenance};
    for (const auto etat : etats) {
        if (vers_texte(etat) == texte) {
            return etat;
        }
    }
    throw ErreurLaboratoire(uincampus::laboratoires::fmt_msg("État de poste inconnu : « {} »", texte));
}

Poste::Poste(std::string id, EtatPoste etat, std::string caracteristiques,
             std::vector<std::string> logiciels)
    : Ressource{std::move(id)}, etat_{etat}, caracteristiques_{std::move(caracteristiques)},
      logiciels_{std::move(logiciels)} {}

bool Poste::possede_logiciel(const std::string& nom) const {
    return std::ranges::find(logiciels_, nom) != logiciels_.end();
}

std::string Poste::description() const {
    return uincampus::laboratoires::fmt_msg("Poste {} [{}] {}", id(), vers_texte(etat_), caracteristiques_);
}

bool operator==(const Poste& a, const Poste& b) {
    return a.id() == b.id() && a.etat() == b.etat() && a.caracteristiques() == b.caracteristiques() &&
           a.logiciels() == b.logiciels();
}

std::ostream& operator<<(std::ostream& sortie, EtatPoste etat) {
    return sortie << vers_texte(etat);
}

std::ostream& operator<<(std::ostream& sortie, const Poste& poste) {
    return sortie << poste.description();
}

}
