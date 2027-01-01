#pragma once
#include <filesystem>
#include <string>
#include <vector>

#include "uincampus/annuaire.hpp"
#include "uincampus/erreur.hpp"
#include "uincampus/laboratoires/parc.hpp"
#include "uincampus/laboratoires/reservation.hpp"

namespace uin::laboratoires {

/// Erreur de lecture ou d'écriture d'un fichier de données (EF-C02, EF-C03).
class ErreurStockage : public uin::ErreurUIN {
public:
    explicit ErreurStockage(const std::string& message) : ErreurUIN(message) {}
};

/// Écrit le parc dans un fichier CSV (version 1, séparateur « ; »).
/// Tout est vérifié avant d'ouvrir le fichier : en cas d'échec, l'ancien fichier reste intact.
/// @throws ErreurStockage si un texte contient « ; », « | » ou un saut de ligne, ou si l'écriture échoue
void sauvegarder_parc(const Parc& parc, const std::filesystem::path& chemin);

/// Lit un parc depuis un fichier CSV. Tout ou rien : une ligne invalide fait échouer le chargement.
/// @throws ErreurStockage avec le nom du fichier, le numéro de ligne et la cause
[[nodiscard]] Parc charger_parc(const std::filesystem::path& chemin);

/// Écrit l'annuaire (étudiants, enseignants, UE) dans un fichier CSV. Même principe que le parc.
/// @throws ErreurStockage si un texte contient « ; », « | » ou un saut de ligne, ou si l'écriture échoue
void sauvegarder_annuaire(const Annuaire& annuaire, const std::filesystem::path& chemin);

/// Lit un annuaire depuis un fichier CSV. Tout ou rien.
/// @throws ErreurStockage avec le nom du fichier, le numéro de ligne et la cause
[[nodiscard]] Annuaire charger_annuaire(const std::filesystem::path& chemin);

/// Vérifie que chaque réservation désigne un laboratoire ou un poste existant du parc.
/// @throws ErreurStockage avec le fichier et le numéro de la réservation fautive
void verifier_references(const Parc& parc, const std::vector<Reservation>& reservations,
                         const std::filesystem::path& chemin);

}
