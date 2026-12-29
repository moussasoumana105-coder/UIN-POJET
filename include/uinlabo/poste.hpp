#pragma once
#include "uinlabo/logiciel.hpp"
#include <string>
#include <string_view>
#include <vector>

namespace labo {

enum class EtatPoste { Disponible, EnMaintenance, HorsService };

class Poste {
public:
    Poste(std::string code, std::string specifications, EtatPoste etat = EtatPoste::Disponible);
    const std::string& code() const noexcept { return code_; }
    const std::string& specifications() const noexcept { return specifications_; }
    EtatPoste etat() const noexcept { return etat_; }
    const std::vector<Logiciel>& logiciels() const noexcept { return logiciels_; }
    void changerEtat(EtatPoste etat) noexcept { etat_ = etat; }
    void installerLogiciel(Logiciel logiciel);
    bool retirerLogiciel(std::string_view nomLogiciel);
    bool possedeLogiciel(std::string_view nomLogiciel, std::string_view versionMinimale = {}) const;
private:
    std::string code_, specifications_;
    EtatPoste etat_{EtatPoste::Disponible};
    std::vector<Logiciel> logiciels_;
};

} // namespace labo
