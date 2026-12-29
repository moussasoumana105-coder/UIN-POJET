#pragma once
#include "uinlabo/poste.hpp"
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace labo {

class Laboratoire {
public:
    Laboratoire(std::string nom, std::string salle, std::size_t capacite);

    const std::string& nom() const noexcept { return nom_; }
    const std::string& salle() const noexcept { return salle_; }
    std::size_t capacite() const noexcept { return capacite_; }
    const std::vector<Poste>& postes() const noexcept { return postes_; }

    void ajouterPoste(Poste poste);
    bool supprimerPoste(std::string_view code);
    Poste* trouverPoste(std::string_view code) noexcept;
    const Poste* trouverPoste(std::string_view code) const noexcept;

    std::size_t postesDisponiblesAvecLogiciel(std::string_view nomLog,
                                             std::string_view minVer = {}) const;

private:
    std::string nom_;
    std::string salle_;
    std::size_t capacite_{0};
    std::vector<Poste> postes_;
};

} // namespace labo
