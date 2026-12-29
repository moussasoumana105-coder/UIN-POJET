#pragma once
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

#include "uincampus/laboratoires/ressource.hpp"

namespace uin::laboratoires {

enum class EtatPoste { disponible, en_panne, en_maintenance };

[[nodiscard]] std::string_view vers_texte(EtatPoste etat) noexcept;

/// @throws ErreurLaboratoire si le texte n'est pas un état connu
[[nodiscard]] EtatPoste etat_poste_depuis_texte(std::string_view texte);

/// Poste informatique d'un laboratoire (LAB-01).
/// Invariant : identifiant non vide (hérité de Ressource) ; l'état est toujours valide.
class Poste final : public Ressource {
public:
    explicit Poste(std::string id, EtatPoste etat = EtatPoste::disponible,
                   std::string caracteristiques = {}, std::vector<std::string> logiciels = {});

    [[nodiscard]] EtatPoste etat() const noexcept { return etat_; }
    [[nodiscard]] bool est_en_panne() const noexcept { return etat_ == EtatPoste::en_panne; }
    void changer_etat(EtatPoste etat) noexcept { etat_ = etat; }

    [[nodiscard]] const std::string& caracteristiques() const noexcept { return caracteristiques_; }
    [[nodiscard]] const std::vector<std::string>& logiciels() const noexcept { return logiciels_; }
    [[nodiscard]] bool possede_logiciel(const std::string& nom) const;

    [[nodiscard]] std::string description() const override;
    [[nodiscard]] bool est_reservable() const noexcept override {
        return etat_ == EtatPoste::disponible;
    }

private:
    EtatPoste etat_;
    std::string caracteristiques_;
    std::vector<std::string> logiciels_;
};

/// Égalité sur tous les champs.
[[nodiscard]] bool operator==(const Poste& a, const Poste& b);
std::ostream& operator<<(std::ostream& sortie, EtatPoste etat);
std::ostream& operator<<(std::ostream& sortie, const Poste& poste);

}
