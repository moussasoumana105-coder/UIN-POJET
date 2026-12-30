#pragma once
#include <cstddef>
#include <string>
#include <vector>

#include "uincampus/laboratoires/poste.hpp"
#include "uincampus/laboratoires/ressource.hpp"

namespace uin::laboratoires {

/// Salle de TP contenant des postes (LAB-01).
/// Invariants : identifiant non vide ; les identifiants des postes sont uniques dans le laboratoire.
/// Les postes sont conservés par valeur : le laboratoire en est l'unique propriétaire.
class Laboratoire final : public Ressource {
public:
    explicit Laboratoire(std::string id, std::vector<std::string> logiciels = {});

    [[nodiscard]] const std::vector<std::string>& logiciels() const noexcept { return logiciels_; }
    [[nodiscard]] bool possede_logiciel(const std::string& nom) const;

    [[nodiscard]] const std::vector<Poste>& postes() const noexcept { return postes_; }
    [[nodiscard]] bool contient_poste(const std::string& identifiant) const;
    [[nodiscard]] std::size_t nombre_postes_disponibles() const;

    /// @throws ErreurLaboratoire si un poste de même identifiant existe déjà (garantie forte)
    void ajouter_poste(Poste poste);

    /// @throws ErreurLaboratoire si le poste est inconnu
    [[nodiscard]] const Poste& poste(const std::string& identifiant) const;
    [[nodiscard]] Poste& poste(const std::string& identifiant);

    [[nodiscard]] std::string description() const override;
    [[nodiscard]] bool est_reservable() const noexcept override { return true; }

private:
    std::vector<std::string> logiciels_;
    std::vector<Poste> postes_;
};

}
