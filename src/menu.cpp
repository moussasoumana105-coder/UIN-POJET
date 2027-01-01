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

Menu::Menu(Parc& parc, ServiceReservation& reservations, Annuaire& annuaire, std::istream& entree,
           std::ostream& sortie, std::filesystem::path dossier)
    : parc_{parc}, reservations_{reservations}, annuaire_{annuaire}, entree_{entree}, sortie_{sortie},
      dossier_{std::move(dossier)} {}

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
    sortie_ << "\n=== Laboratoires et parc informatique ===\n"
               " 1. Afficher l'inventaire\n"
               " 2. Ajouter un laboratoire\n"
               " 3. Ajouter un poste\n"
               " 4. Changer l'état d'un poste\n"
               " 5. Signaler un incident\n"
               " 6. Faire avancer un incident\n"
               " 7. Réserver un laboratoire\n"
               " 8. Réserver un poste\n"
               " 9. Afficher les réservations\n"
               "10. Statistiques des incidents\n"
               "11. Exporter l'inventaire (CSV)\n"
               "12. Sauvegarder\n"
               "13. Ajouter un étudiant\n"
               "14. Ajouter un enseignant\n"
               "15. Ajouter une UE\n"
               " 0. Quitter\n";
}

void Menu::ajouter_laboratoire() {
    const auto id = lire_texte("Identifiant du laboratoire");
    const auto logiciels = lire_liste("Logiciels installés (séparés par des virgules, vide = aucun)");
    parc_.ajouter_laboratoire(Laboratoire{id, logiciels});
    sortie_ << "Laboratoire ajouté.\n";
}

void Menu::ajouter_poste() {
    const auto labo = lire_texte("Laboratoire du poste");
    const auto id = lire_texte("Identifiant du poste");
    const auto caracteristiques = lire_texte_optionnel("Caractéristiques (vide = aucune)");
    const auto logiciels = lire_liste("Logiciels installés (séparés par des virgules, vide = aucun)");
    parc_.ajouter_poste(labo, Poste{id, EtatPoste::disponible, caracteristiques, logiciels});
    sortie_ << "Poste ajouté.\n";
}

void Menu::changer_etat_poste() {
    const auto id = lire_texte("Identifiant du poste");
    const int choix = lire_entier("État : 1 = disponible, 2 = en panne, 3 = en maintenance", 1, 3);
    constexpr EtatPoste etats[] = {EtatPoste::disponible, EtatPoste::en_panne, EtatPoste::en_maintenance};
    parc_.changer_etat_poste(id, etats[choix - 1]);
    sortie_ << "État modifié.\n";
}

void Menu::signaler_incident() {
    const auto poste = lire_texte("Identifiant du poste");
    const auto description = lire_texte("Description de l'incident");
    sortie_ << parc_.signaler_incident(poste, description) << '\n';
}

void Menu::faire_avancer_incident() {
    const int numero = lire_entier("Numéro de l'incident", 1, 1000000);
    sortie_ << parc_.faire_avancer_incident(numero) << '\n';
}

void Menu::reserver_laboratoire() {
    const auto id = lire_texte("Laboratoire à réserver");
    const auto& enseignant = annuaire_.enseignant(lire_texte("Identifiant de l'enseignant"));
    const auto& ue = annuaire_.ue(lire_texte("Code de l'UE"));
    const auto creneau = lire_creneau();
    static_cast<void>(
        reservations_.reserver_laboratoire(parc_.laboratoire(id), enseignant.id(), ue.logiciels_requis(), creneau));
    sortie_ << "Laboratoire réservé.\n";
}

void Menu::reserver_poste() {
    const auto id = lire_texte("Poste à réserver");
    const auto& etudiant = annuaire_.etudiant(lire_texte("Matricule de l'étudiant"));
    const auto creneau = lire_creneau();
    static_cast<void>(reservations_.reserver_poste(parc_.poste(id), etudiant.matricule(), creneau));
    sortie_ << "Poste réservé.\n";
}

void Menu::afficher_reservations() {
    if (reservations_.reservations().empty()) {
        sortie_ << "Aucune réservation.\n";
        return;
    }
    for (const auto& r : reservations_.reservations()) {
        sortie_ << std::format("{} {} par {} le {} de {} à {}\n",
                               r.type() == TypeRessource::poste ? "Poste" : "Laboratoire", r.ressource(),
                               r.demandeur(), formater_jour(r.creneau().jour()),
                               formater_heure(r.creneau().debut()), formater_heure(r.creneau().fin()));
    }
}

void Menu::exporter() {
    const auto chemin = dossier_ / "inventaire.csv";
    exporter_inventaire_csv(parc_, chemin);
    sortie_ << "Inventaire exporté dans " << chemin.string() << '\n';
}

void Menu::ajouter_etudiant() {
    const auto matricule = lire_texte("Matricule de l'étudiant");
    const auto nom = lire_texte("Nom de l'étudiant");
    annuaire_.ajouter(Etudiant{matricule, nom});
    sortie_ << "Étudiant ajouté.\n";
}

void Menu::ajouter_enseignant() {
    const auto identifiant = lire_texte("Identifiant de l'enseignant");
    const auto nom = lire_texte("Nom de l'enseignant");
    annuaire_.ajouter(Enseignant{identifiant, nom});
    sortie_ << "Enseignant ajouté.\n";
}

void Menu::ajouter_ue() {
    const auto code = lire_texte("Code de l'UE");
    const auto intitule = lire_texte("Intitulé de l'UE");
    const auto logiciels = lire_liste("Logiciels requis par l'UE (séparés par des virgules, vide = aucun)");
    annuaire_.ajouter(UE{code, intitule, logiciels});
    sortie_ << "UE ajoutée.\n";
}

void Menu::sauvegarder() {
    sauvegarder_parc(parc_, dossier_ / "parc.csv");
    sauvegarder_csv(reservations_.reservations(), dossier_ / "reservations.csv");
    sauvegarder_annuaire(annuaire_, dossier_ / "personnes.csv");
    sortie_ << "Données sauvegardées dans " << dossier_.string() << '\n';
}

int Menu::executer() {
    try {
        while (true) {
            afficher_menu();
            const int choix = lire_entier("Votre choix", 0, 15);
            try {
                switch (choix) {
                case 0:
                    if (confirmer("Sauvegarder avant de quitter")) {
                        sauvegarder();
                    }
                    return 0;
                case 1:
                    afficher_inventaire(sortie_, parc_);
                    break;
                case 2:
                    ajouter_laboratoire();
                    break;
                case 3:
                    ajouter_poste();
                    break;
                case 4:
                    changer_etat_poste();
                    break;
                case 5:
                    signaler_incident();
                    break;
                case 6:
                    faire_avancer_incident();
                    break;
                case 7:
                    reserver_laboratoire();
                    break;
                case 8:
                    reserver_poste();
                    break;
                case 9:
                    afficher_reservations();
                    break;
                case 10:
                    afficher_statistiques_incidents(sortie_, parc_);
                    break;
                case 11:
                    exporter();
                    break;
                case 12:
                    sauvegarder();
                    break;
                case 13:
                    ajouter_etudiant();
                    break;
                case 14:
                    ajouter_enseignant();
                    break;
                case 15:
                    ajouter_ue();
                    break;
                default:
                    break;
                }
            } catch (const uin::ErreurUIN& erreur) {
                sortie_ << "Erreur : " << erreur.what() << '\n';
            }
        }
    } catch (const SaisieInterrompue&) {
        sortie_ << "\nSaisie interrompue.\n";
        return 2;
    }
}

}
