#include "uincampus/laboratoires/reservation.hpp"
#include <algorithm>
#include <charconv>
#include <format>
#include <fstream>
#include <iterator>
#include <sstream>

namespace uin::laboratoires {

Reservation::Reservation(TypeRessource type, std::string ressource, std::string demandeur,
                         Creneau creneau)
    : type_{type}, ressource_{std::move(ressource)}, demandeur_{std::move(demandeur)},
      creneau_{creneau} {
    if (ressource_.empty() || demandeur_.empty())
        throw ErreurReservation("Réservation invalide : ressource et demandeur obligatoires");
}

std::optional<Reservation> ServiceReservation::conflit(TypeRessource type,
        const std::string& ressource, const Creneau& creneau) const {
    const auto it = std::ranges::find_if(reservations_, [&](const Reservation& r) {
        return r.type() == type && r.ressource() == ressource && r.creneau().chevauche(creneau);
    });
    if (it == reservations_.end()) return std::nullopt;
    return *it;
}

std::size_t ServiceReservation::nombre_dans_la_semaine(const std::string& matricule,
                                                       const Creneau& creneau) const {
    const auto n = std::ranges::count_if(reservations_, [&](const Reservation& r) {
        return r.type() == TypeRessource::poste && r.demandeur() == matricule &&
               r.creneau().semaine() == creneau.semaine();
    });
    return static_cast<std::size_t>(n);
}

const Reservation& ServiceReservation::reserver_laboratoire(const Laboratoire& labo,
        const std::string& enseignant, const std::vector<std::string>& requis,
        const Creneau& creneau) {
    std::vector<std::string> manquants;
    std::ranges::copy_if(requis, std::back_inserter(manquants),
                         [&](const std::string& n) { return !labo.possede_logiciel(n); });
    if (!manquants.empty()) {
        std::string liste;
        for (const auto& n : manquants) liste += (liste.empty() ? "" : ", ") + n;
        throw LogicielsManquants(std::format("Laboratoire {} : logiciels manquants ({})", labo.id(), liste));
    }
    if (conflit(TypeRessource::laboratoire, labo.id(), creneau))
        throw ConflitReservation(std::format("Laboratoire {} déjà réservé sur ce créneau", labo.id()));
    return reservations_.emplace_back(TypeRessource::laboratoire, labo.id(), enseignant, creneau);
}

const Reservation& ServiceReservation::reserver_poste(const Poste& poste,
        const std::string& matricule, const Creneau& creneau) {
    if (poste.est_en_panne())
        throw PosteIndisponible(std::format("Poste {} en panne : réservation impossible", poste.id()));
    if (conflit(TypeRessource::poste, poste.id(), creneau))
        throw ConflitReservation(std::format("Poste {} déjà réservé sur ce créneau", poste.id()));
    if (nombre_dans_la_semaine(matricule, creneau) >= quota_)
        throw QuotaDepasse(std::format("Quota de {} réservations par semaine atteint pour {}", quota_, matricule));
    return reservations_.emplace_back(TypeRessource::poste, poste.id(), matricule, creneau);
}

void sauvegarder_csv(const std::vector<Reservation>& reservations,
                     const std::filesystem::path& chemin) {
    std::ofstream sortie{chemin};
    if (!sortie)
        throw ErreurReservation(std::format("Impossible d'écrire le fichier {}", chemin.string()));
    sortie << "type;ressource;demandeur;jour;debut;fin\n";
    for (const auto& r : reservations) {
        sortie << (r.type() == TypeRessource::poste ? "poste" : "laboratoire") << ';'
               << r.ressource() << ';' << r.demandeur() << ';'
               << r.creneau().jour().time_since_epoch().count() << ';'
               << r.creneau().debut().count() << ';' << r.creneau().fin().count() << '\n';
    }
}

namespace {
int lire_entier(const std::string& t, const std::filesystem::path& chemin, int ligne) {
    int v{};
    const auto [fin, code] = std::from_chars(t.data(), t.data() + t.size(), v);
    if (code != std::errc{} || fin != t.data() + t.size())
        throw ErreurReservation(std::format("{} ligne {} : nombre invalide « {} »", chemin.string(), ligne, t));
    return v;
}
}

// Tout ou rien : une ligne invalide fait échouer tout le chargement.
std::vector<Reservation> charger_csv(const std::filesystem::path& chemin) {
    std::ifstream entree{chemin};
    if (!entree)
        throw ErreurReservation(std::format("Impossible d'ouvrir le fichier {}", chemin.string()));
    std::vector<Reservation> resultat;
    std::string texte;
    int ligne = 0;
    while (std::getline(entree, texte)) {
        ++ligne;
        if (ligne == 1 || texte.empty()) continue;
        std::istringstream flux{texte};
        std::vector<std::string> c;
        std::string champ;
        while (std::getline(flux, champ, ';')) c.push_back(champ);
        if (c.size() != 6 || (c[0] != "poste" && c[0] != "laboratoire"))
            throw ErreurReservation(std::format("{} ligne {} : format invalide", chemin.string(), ligne));
        const auto type = c[0] == "poste" ? TypeRessource::poste : TypeRessource::laboratoire;
        const std::chrono::sys_days jour{std::chrono::days{lire_entier(c[3], chemin, ligne)}};
        const std::chrono::minutes debut{lire_entier(c[4], chemin, ligne)};
        const std::chrono::minutes fin{lire_entier(c[5], chemin, ligne)};
        try {
            resultat.emplace_back(type, c[1], c[2], Creneau{jour, debut, fin});
        } catch (const ErreurReservation& e) {
            throw ErreurReservation(std::format("{} ligne {} : {}", chemin.string(), ligne, e.what()));
        }
    }
    return resultat;
}
}
