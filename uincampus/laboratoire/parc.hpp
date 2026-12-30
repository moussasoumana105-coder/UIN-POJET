#pragma once
#include <string>
#include <vector>

#include "uincampus/laboratoires/incident.hpp"
#include "uincampus/laboratoires/laboratoire.hpp"

namespace uin::laboratoires {

/// Parc informatique : l'ensemble des laboratoires, de leurs postes et des incidents (LAB-01, LAB-03).
/// Invariants : identifiants de laboratoires uniques ; identifiants de postes uniques dans tout le parc ;
/// chaque incident désigne un poste existant ; numéros d'incident uniques.
/// Chaque opération qui échoue par exception laisse le parc inchangé.
class Parc {
public:
    /// @throws ErreurLaboratoire si l'identifiant existe déjà
    void ajouter_laboratoire(Laboratoire laboratoire);

    /// @throws ErreurLaboratoire si le laboratoire est inconnu ou si le poste existe déjà dans le parc
    void ajouter_poste(const std::string& laboratoire_id, Poste poste);

    /// @throws ErreurLaboratoire si l'identifiant est inconnu
    [[nodiscard]] const Laboratoire& laboratoire(const std::string& id) const;
    [[nodiscard]] const Poste& poste(const std::string& id) const;

    /// @throws ErreurLaboratoire si le poste est inconnu
    void changer_etat_poste(const std::string& poste_id, EtatPoste etat);

    /// Crée un incident (état « signalé ») et met le poste en panne.
    /// @throws ErreurLaboratoire si le poste est inconnu ou la description vide
    const Incident& signaler_incident(const std::string& poste_id, std::string description);

    /// Signalé -> en cours (poste en maintenance) -> résolu (poste disponible s'il n'a plus d'incident ouvert).
    /// @throws ErreurLaboratoire si l'incident est inconnu ou déjà résolu
    const Incident& faire_avancer_incident(int incident_id);

    /// Recharge un incident existant (chargement de fichier) sans modifier l'état du poste.
    /// @throws ErreurLaboratoire si le poste est inconnu ou si le numéro existe déjà
    void restaurer_incident(Incident incident);

    [[nodiscard]] const std::vector<Laboratoire>& laboratoires() const noexcept { return laboratoires_; }
    [[nodiscard]] const std::vector<Incident>& incidents() const noexcept { return incidents_; }

private:
    [[nodiscard]] Laboratoire& laboratoire_modifiable(const std::string& id);
    [[nodiscard]] Poste& poste_modifiable(const std::string& id);
    [[nodiscard]] bool poste_existe(const std::string& id) const;

    std::vector<Laboratoire> laboratoires_;
    std::vector<Incident> incidents_;
    int prochain_id_{1};
};

}
