#include "uinlabo/poste.hpp"
#include "uinlabo/erreurs.hpp"
#include <algorithm>
#include <utility>

namespace labo {

Poste::Poste(std::string code, std::string specs, EtatPoste etat)
    : code_(std::move(code)), specifications_(std::move(specs)), etat_(etat) {
    if (code_.empty()) { throw ErreurValidation{"Code poste vide"}; }
}

void Poste::installerLogiciel(Logiciel log) {
    for (auto& l : logiciels_) {
        if (l.nom() == log.nom()) { l = std::move(log); return; }
    }
    logiciels_.push_back(std::move(log));
}

bool Poste::retirerLogiciel(std::string_view nom) {
    auto it = std::remove_if(logiciels_.begin(), logiciels_.end(),
        [nom](const Logiciel& l) { return l.nom() == nom; });
    if (it == logiciels_.end()) { return false; }
    logiciels_.erase(it, logiciels_.end());
    return true;
}

bool Poste::possedeLogiciel(std::string_view nom, std::string_view minVer) const {
    return std::any_of(logiciels_.begin(), logiciels_.end(),
        [nom, minVer](const Logiciel& l) { return correspondLogiciel(l, nom, minVer); });
}
} // namespace labo
