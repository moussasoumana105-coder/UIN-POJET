#include <cstddef>
#include <filesystem>
#include <iostream>
#include <span>
#include <string_view>

#include "uincampus/laboratoires/menu.hpp"
#include "uincampus/laboratoires/stockage.hpp"

namespace {

constexpr std::string_view version = "uin-laboratoires 1.0";

void afficher_aide() {
    std::cout << "Usage : uin-laboratoires [--donnees DOSSIER] [--aide] [--version]\n"
                 "  --donnees DOSSIER  dossier contenant parc.csv, reservations.csv et personnes.csv (défaut : .)\n"
                 "  --aide             affiche cette aide\n"
                 "  --version          affiche la version\n"
                 "Codes de retour : 0 succès, 1 erreur, 2 saisie interrompue.\n";
}

}

int main(int argc, char* argv[]) {
    using namespace uin::laboratoires;

    const std::span<char*> arguments{argv, static_cast<std::size_t>(argc)};
    std::filesystem::path dossier = ".";
    for (std::size_t i = 1; i < arguments.size(); ++i) {
        const std::string_view option{arguments[i]};
        if (option == "--aide") {
            afficher_aide();
            return 0;
        }
        if (option == "--version") {
            std::cout << version << '\n';
            return 0;
        }
        if (option == "--donnees" && i + 1 < arguments.size()) {
            dossier = arguments[++i];
        } else {
            std::cerr << "Option inconnue ou incomplète : " << option << "\n";
            afficher_aide();
            return 1;
        }
    }

    try {
        Parc parc;
        ServiceReservation reservations;
        uin::Annuaire annuaire;
        const auto fichier_personnes = dossier / "personnes.csv";
        if (std::filesystem::exists(fichier_personnes)) {
            annuaire = charger_annuaire(fichier_personnes);
        }
        const auto fichier_parc = dossier / "parc.csv";
        if (std::filesystem::exists(fichier_parc)) {
            parc = charger_parc(fichier_parc);
        }
        const auto fichier_reservations = dossier / "reservations.csv";
        if (std::filesystem::exists(fichier_reservations)) {
            auto chargees = charger_csv(fichier_reservations);
            verifier_references(parc, chargees, fichier_reservations);
            reservations.remplacer(std::move(chargees));
        }
        Menu menu{parc, reservations, annuaire, std::cin, std::cout, dossier};
        return menu.executer();
    } catch (const uin::ErreurUIN& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
}
