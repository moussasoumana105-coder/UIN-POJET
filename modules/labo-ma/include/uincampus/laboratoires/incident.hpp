#pragma once
#include <ostream>
#include <string>
#include <string_view>

#include "uincampus/laboratoires/erreurs_domaine.hpp"

namespace uin::laboratoires {

enum class EtatIncident { signale, en_cours, resolu };

[[nodiscard]] std::string_view vers_texte(EtatIncident etat) noexcept;

/// @throws ErreurLaboratoire si le texte n'est pas un état connu
[[nodiscard]] EtatIncident etat_incident_depuis_texte(std::string_view texte);

/// Incident signalé sur un poste (LAB-03). Le poste est désigné par son identifiant.
/// Invariants : numéro > 0, poste et description non vides ;
/// l'état ne fait qu'avancer : signalé, puis en cours, puis résolu.
class Incident {
public:
    /// @throws ErreurLaboratoire si un invariant n'est pas respecté
    Incident(int id, std::string poste_id, std::string description,
             EtatIncident etat = EtatIncident::signale);

    [[nodiscard]] int id() const noexcept { return id_; }
    [[nodiscard]] const std::string& poste_id() const noexcept { return poste_id_; }
    [[nodiscard]] const std::string& description() const noexcept { return description_; }
    [[nodiscard]] EtatIncident etat() const noexcept { return etat_; }
    [[nodiscard]] bool est_resolu() const noexcept { return etat_ == EtatIncident::resolu; }

    /// Passe à l'état suivant. @throws ErreurLaboratoire si l'incident est déjà résolu (garantie forte)
    void faire_avancer();

private:
    int id_;
    std::string poste_id_;
    std::string description_;
    EtatIncident etat_;
};

[[nodiscard]] bool operator==(const Incident& a, const Incident& b);
std::ostream& operator<<(std::ostream& sortie, EtatIncident etat);
std::ostream& operator<<(std::ostream& sortie, const Incident& incident);

}
