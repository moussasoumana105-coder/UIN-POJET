#pragma once
#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>
#include <utility>
#include "uincampus/laboratoires/creneau.hpp"
#include "uincampus/laboratoires/Laboratoire.hpp"
#include "uincampus/laboratoires/poste.hpp"
#include "uincampus/laboratoires/exceptions.hpp"
namespace uin::laboratoires {

enum class TypeRessource { laboratoire, poste };

/// Réservation liée par identifiants. Invariant : ressource et demandeur non vides.
class Reservation {
public:
    Reservation(TypeRessource type, std::string ressource, std::string demandeur, Creneau creneau);
    [[nodiscard]] TypeRessource type() const noexcept { return type_; }
    [[nodiscard]] const std::string& ressource() const noexcept { return ressource_; }
    [[nodiscard]] const std::string& demandeur() const noexcept { return demandeur_; }
    [[nodiscard]] const Creneau& creneau() const noexcept { return creneau_; }
    [[nodiscard]] bool operator==(const Reservation&) const = default;
private:
    TypeRessource type_;
    std::string ressource_, demandeur_;
    Creneau creneau_;
};

/// Garantie forte : une réservation refusée ne modifie rien.
class ServiceReservation {
public:
    explicit ServiceReservation(std::size_t quota_par_semaine = 4) : quota_{quota_par_semaine} {}
    /// @throws LogicielsManquants, ConflitReservation
    const Reservation& reserver_laboratoire(const Laboratoire&, const std::string& enseignant,
                                            const std::vector<std::string>& logiciels_requis,
                                            const Creneau&);
    /// @throws PosteIndisponible, ConflitReservation, QuotaDepasse
    const Reservation& reserver_poste(const Poste&, const std::string& matricule, const Creneau&);
    [[nodiscard]] std::optional<Reservation> conflit(TypeRessource, const std::string& ressource,
                                                     const Creneau&) const;
    [[nodiscard]] std::size_t nombre_dans_la_semaine(const std::string& matricule,
                                                     const Creneau&) const;
    [[nodiscard]] const std::vector<Reservation>& reservations() const noexcept { return reservations_; }
    void remplacer(std::vector<Reservation> reservation) { reservations_ = std::move(reservation); }
    
private:
    std::size_t quota_;
    std::vector<Reservation> reservations_;
};

void sauvegarder_csv(const std::vector<Reservation>&, const std::filesystem::path&);
[[nodiscard]] std::vector<Reservation> charger_csv(const std::filesystem::path&);
}
