#include "uinlabo/laboratoire.hpp"
#include "uinlabo/erreurs.hpp"
#include <algorithm>
#include <utility>

namespace labo {

Laboratoire::Laboratoire(std::string nom, std::string salle, std::size_t capacite)
    : nom_(std::move(nom)), salle_(std::move(salle)), capacite_(capacite) {
    if (nom_.empty() || salle_.empty()) {
        throw ErreurValidation{"Nom ou salle de laboratoire vide"};
    }
    if (capacite_ == 0) {
        throw ErreurValidation{"Capacite de laboratoire invalide"};
    }
}

void Laboratoire::ajouterPoste(Poste poste) {
    if (postes_.size() >= capacite_) {
        throw ErreurConflit{"Capacite maximale du laboratoire atteinte"};
    }
    if (trouverPoste(poste.code()) != nullptr) {
        throw ErreurConflit{"Code de poste deja present"};
    }
    postes_.push_back(std::move(poste));
}

bool Laboratoire::supprimerPoste(std::string_view code) {
    auto it = std::remove_if(postes_.begin(), postes_.end(),
        [code](const Poste& p) { return p.code() == code; });
    if (it == postes_.end()) { return false; }
    postes_.erase(it, postes_.end());
    return true;
}

Poste* Laboratoire::trouverPoste(std::string_view code) noexcept {
    for (auto& p : postes_) {
        if (p.code() == code) { return &p; }
    }
    return nullptr;
}

const Poste* Laboratoire::trouverPoste(std::string_view code) const noexcept {
    for (const auto& p : postes_) {
        if (p.code() == code) { return &p; }
    }
    return nullptr;
}

std::size_t Laboratoire::postesDisponiblesAvecLogiciel(std::string_view nomLog,
                                                      std::string_view minVer) const {
    std::size_t count = 0;
    for (const auto& p : postes_) {
        if (p.etat() == EtatPoste::Disponible && p.possedeLogiciel(nomLog, minVer)) {
            ++count;
        }
    }
    return count;
}

} // namespace labo
