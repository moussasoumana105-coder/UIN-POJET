#include "uincampus/laboratoires/menu.hpp"

#include <charconv>
#include <format>
#include <optional>
#include <utility>

#include "uincampus/laboratoires/rapport.hpp"
#include "uincampus/laboratoires/stockage.hpp"

namespace uin::laboratoires {

namespace {

std::optional<int> vers_entier(std::string_view texte) {
    int valeur{};
    const auto [fin, code] = std::from_chars(texte.data(), texte.data() + texte.size(), valeur);
    if (code != std::errc{} || fin != texte.data() + texte.size()) {
        return std::nullopt;
    }
    return valeur;
}

std::vector<std::string_view> decouper(std::string_view texte, char separateur) {
    std::vector<std::string_view> morceaux;
    std::size_t debut = 0;
    while (true) {
        const auto fin = texte.find(separateur, debut);
        if (fin == std::string_view::npos) {
            morceaux.push_back(texte.substr(debut));
            return morceaux;
        }
        morceaux.push_back(texte.substr(debut, fin - debut));
        debut = fin + 1;
    }
}

std::string_view sans_espaces(std::string_view texte) {
    while (!texte.empty() && texte.front() == ' ') {
        texte.remove_prefix(1);
    }
    while (!texte.empty() && texte.back() == ' ') {
        texte.remove_suffix(1);
    }
    return texte;
}

std::string formater_heure(std::chrono::minutes m) {
    return std::format("{:02}:{:02}", m.count() / 60, m.count() % 60);
}

std::string formater_jour(std::chrono::sys_days jour) {
    const std::chrono::year_month_day ymd{jour};
    return std::format("{:02}/{:02}/{}", static_cast<unsigned>(ymd.day()), static_cast<unsigned>(ymd.month()),
                       static_cast<int>(ymd.year()));
}

}

Menu::Menu(Parc& parc, ServiceReservation& reservations, std::istream& entree, std::ostream& sortie,
           std::filesystem::path dossier)
    : parc_{parc}, reservations_{reservations}, entree_{entree}, sortie_{sortie}, dossier_{std::move(dossier)} {}

std::string Menu::lire_ligne(std::string_view invite) {
    sortie_ << invite << " : " << std::flush;
    std::string ligne;
    if (!std::getline(entree_, ligne)) {
        throw SaisieInterrompue{};
    }
    if (!ligne.empty() && ligne.back() == '\r') {
        ligne.pop_back();
    }
    return ligne;
}

std::string Menu::lire_texte_optionnel(std::string_view invite) {
    while (true) {
        std::string ligne = lire_ligne(invite);
        if (ligne.find_first_of(";|") != std::string::npos) {
            sortie_ << "  Les caractères ; et | sont interdits. Recommencez.\n";
            continue;
        }
        return ligne;
    }
}

std::string Menu::lire_texte(std::string_view invite) {
    while (true) {
        std::string ligne = lire_texte_optionnel(invite);
        if (ligne.empty()) {
            sortie_ << "  Valeur obligatoire. Recommencez.\n";
            continue;
        }
        return ligne;
    }
}

std::vector<std::string> Menu::lire_liste(std::string_view invite) {
    const std::string ligne = lire_texte_optionnel(invite);
    std::vector<std::string> resultat;
    for (const auto morceau : decouper(ligne, ',')) {
        const auto nettoye = sans_espaces(morceau);
        if (!nettoye.empty()) {
            resultat.emplace_back(nettoye);
        }
    }
    return resultat;
}

int Menu::lire_entier(std::string_view invite, int minimum, int maximum) {
    while (true) {
        const std::string ligne = lire_ligne(invite);
        const auto valeur = vers_entier(sans_espaces(ligne));
        if (valeur && *valeur >= minimum && *valeur <= maximum) {
            return *valeur;
        }
        sortie_ << std::format("  Entrez un nombre entier entre {} et {}.\n", minimum, maximum);
    }
}

bool Menu::confirmer(std::string_view invite) {
    while (true) {
        const std::string ligne = lire_ligne(std::format("{} (o/n)", invite));
        if (ligne == "o" || ligne == "O") {
            return true;
        }
        if (ligne == "n" || ligne == "N") {
            return false;
        }
        sortie_ << "  Répondez par o ou n.\n";
    }
}

Creneau Menu::lire_creneau() {
    std::chrono::sys_days jour{};
    while (true) {
        const std::string ligne = lire_ligne("Date (jj/mm/aaaa)");
        const auto parties = decouper(ligne, '/');
        if (parties.size() == 3) {
            const auto j = vers_entier(parties[0]);
            const auto m = vers_entier(parties[1]);
            const auto a = vers_entier(parties[2]);
            if (j && m && a && *j >= 1 && *j <= 31 && *m >= 1 && *m <= 12) {
                const std::chrono::year_month_day ymd{std::chrono::year{*a},
                                                      std::chrono::month{static_cast<unsigned>(*m)},
                                                      std::chrono::day{static_cast<unsigned>(*j)}};
                if (ymd.ok()) {
                    jour = std::chrono::sys_days{ymd};
                    break;
                }
            }
        }
        sortie_ << "  Date invalide (exemple : 05/01/2027).\n";
    }
    const auto lire_heure = [this](std::string_view invite) {
        while (true) {
            const std::string ligne = lire_ligne(invite);
            const auto parties = decouper(ligne, ':');
            if (parties.size() == 2) {
                const auto h = vers_entier(parties[0]);
                const auto m = vers_entier(parties[1]);
                if (h && m && *h >= 0 && *h <= 23 && *m >= 0 && *m <= 59) {
                    return std::chrono::minutes{*h * 60 + *m};
                }
            }
            sortie_ << "  Heure invalide (exemple : 08:30).\n";
        }
    };
    const auto debut = lire_heure("Heure de début (hh:mm)");
    const auto fin = lire_heure("Heure de fin (hh:mm)");
    return Creneau{jour, debut, fin};
}

void Menu::afficher_menu() {
    sortie_
