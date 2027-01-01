#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "uincampus/laboratoires/menu.hpp"
#include "uincampus/laboratoires/rapport.hpp"
#include "uincampus/laboratoires/stockage.hpp"

using namespace uin::laboratoires;

namespace {

template <typename Exception, typename Action>
bool lance(Action&& action) {
    try {
        action();
    } catch (const Exception&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

Parc parc_exemple() {
    Parc parc;
    parc.ajouter_laboratoire(Laboratoire{"LAB-A", {"g++", "cmake"}});
    parc.ajouter_poste("LAB-A", Poste{"PC-01"});
    parc.ajouter_poste("LAB-A", Poste{"PC-02", EtatPoste::disponible, "i5 16 Go", {"g++"}});
    static_cast<void>(parc.signaler_incident("PC-02", "Écran noir"));
    return parc;
}

std::string inventaire(const Parc& parc) {
    std::ostringstream texte;
    afficher_inventaire(texte, parc);
    return texte.str();
}

std::string lire_fichier(const std::filesystem::path& chemin) {
    std::ifstream entree{chemin};
    return {std::istreambuf_iterator<char>{entree}, std::istreambuf_iterator<char>{}};
}

void ecrire_fichier(const std::filesystem::path& chemin, const std::string& contenu) {
    std::ofstream sortie{chemin};
    sortie << contenu;
}

std::filesystem::path temporaire(const std::string& nom) {
    return std::filesystem::temp_directory_path() / nom;
}

}

int main() {
    using Cas = std::pair<std::string, std::function<bool()>>;
    const std::vector<Cas> cas{
        {"Aller-retour du parc par fichier CSV", [] {
             const auto chemin = temporaire("parc_test.csv");
             const Parc origine = parc_exemple();
             sauvegarder_parc(origine, chemin);
             const Parc relu = charger_parc(chemin);
             std::filesystem::remove(chemin);
             return inventaire(origine) == inventaire(relu) && relu.incidents() == origine.incidents();
         }},
        {"ERREUR : état de poste inconnu, message avec le numéro de ligne", [] {
             const auto chemin = temporaire("parc_corrompu.csv");
             ecrire_fichier(chemin, "version;1\nlaboratoire;LAB-A;g++\nposte;LAB-A;PC-01;cassé;i5;g++\n");
             std::string message;
             try {
                 static_cast<void>(charger_parc(chemin));
             } catch (const ErreurStockage& e) {
                 message = e.what();
             }
             std::filesystem::remove(chemin);
             return message.find("ligne 3") != std::string::npos;
         }},
        {"ERREUR : poste dans un laboratoire inconnu refusé", [] {
             const auto chemin = temporaire("parc_reference.csv");
             ecrire_fichier(chemin, "version;1\nposte;LAB-X;PC-01;disponible;i5;g++\n");
             const bool refuse = lance<ErreurStockage>([&] { static_cast<void>(charger_parc(chemin)); });
             std::filesystem::remove(chemin);
             return refuse;
         }},
        {"ERREUR : texte interdit refusé et ancien fichier intact", [] {
             const auto chemin = temporaire("parc_sur.csv");
             sauvegarder_parc(parc_exemple(), chemin);
             const std::string avant = lire_fichier(chemin);
             Parc mauvais = parc_exemple();
             static_cast<void>(mauvais.signaler_incident("PC-01", "souris; clavier"));
             const bool refuse = lance<ErreurStockage>([&] { sauvegarder_parc(mauvais, chemin); });
             const bool intact = lire_fichier(chemin) == avant;
             std::filesystem::remove(chemin);
             return refuse && intact;
         }},
        {"ERREUR : réservation d'une ressource inconnue refusée", [] {
             ServiceReservation service;
             const Parc parc = parc_exemple();
             std::vector<Reservation> reservations;
             const Creneau creneau{std::chrono::sys_days{std::chrono::year{2027} / 1 / 5}, std::chrono::hours{8},
                                   std::chrono::hours{10}};
             reservations.emplace_back(TypeRessource::poste, "PC-99", "E001", creneau);
             return lance<ErreurStockage>([&] { verifier_references(parc, reservations, "reservations.csv"); });
         }},
        {"Export CSV : BOM, en-tête et une ligne par poste", [] {
             const auto chemin = temporaire("inventaire_test.csv");
             exporter_inventaire_csv(parc_exemple(), chemin);
             const std::string contenu = lire_fichier(chemin);
             std::filesystem::remove(chemin);
             return contenu.starts_with("\xEF\xBB\xBF" "laboratoire;poste;etat") &&
                    contenu.find("LAB-A;PC-02;en_panne;i5 16 Go;g++") != std::string::npos;
         }},
        {"Annuaire : sauvegarde puis rechargement identiques", [] {
             uin::Annuaire annuaire;
             annuaire.ajouter(uin::Etudiant{"E001", "Awa Issa"});
             annuaire.ajouter(uin::Enseignant{"ENS-1", "Dr Moussa"});
             annuaire.ajouter(uin::UE{"INF101", "Programmation", {"g++", "cmake"}});
             const auto chemin = temporaire("personnes_test.csv");
             sauvegarder_annuaire(annuaire, chemin);
             const auto relu = charger_annuaire(chemin);
             std::filesystem::remove(chemin);
             return relu.etudiant("E001").nom() == "Awa Issa" && relu.enseignant("ENS-1").nom() == "Dr Moussa" &&
                    relu.ue("INF101").logiciels_requis().size() == 2;
         }},
        {"Annuaire : fichier corrompu refusé avec la ligne en cause", [] {
             const auto chemin = temporaire("personnes_mauvais.csv");
             {
                 std::ofstream f{chemin};
                 f << "version;1\netudiant;E001;Awa\netudiant;E001;Doublon\n";
             }
             bool ok = false;
             try {
                 static_cast<void>(charger_annuaire(chemin));
             } catch (const ErreurStockage& e) {
                 ok = std::string{e.what()}.find("ligne 3") != std::string::npos;
             }
             std::filesystem::remove(chemin);
             return ok;
         }},
        {"Menu : réservation d'un poste pour un étudiant inconnu refusée", [] {
             Parc parc = parc_exemple();
             ServiceReservation service;
             uin::Annuaire annuaire;
             std::istringstream entree{"8\nPC-01\nE404\n0\nn\n"};
             std::ostringstream sortie;
             Menu menu{parc, service, annuaire, entree, sortie, temporaire("menu_test")};
             static_cast<void>(menu.executer());
             return service.reservations().empty() && sortie.str().find("Étudiant inconnu : E404") != std::string::npos;
         }},
        {"Menu : ajout d'un laboratoire puis quitter sans sauvegarder", [] {
             Parc parc;
             ServiceReservation service;
             uin::Annuaire annuaire;
             std::istringstream entree{"2\nLAB-A\ng++, cmake\n0\nn\n"};
             std::ostringstream sortie;
             Menu menu{parc, service, annuaire, entree, sortie, temporaire("menu_test")};
             const int code = menu.executer();
             return code == 0 && parc.laboratoires().size() == 1;
         }},
        {"Menu : saisie invalide redemandée, erreur métier affichée", [] {
             Parc parc;
             ServiceReservation service;
             uin::Annuaire annuaire;
             std::istringstream entree{"abc\n99\n5\nPC-99\nPanne\n0\nn\n"};
             std::ostringstream sortie;
             Menu menu{parc, service, annuaire, entree, sortie, temporaire("menu_test")};
             const int code = menu.executer();
             const std::string texte = sortie.str();
             return code == 0 && texte.find("Entrez un nombre entier") != std::string::npos &&
                    texte.find("Erreur : Poste inconnu : PC-99") != std::string::npos;
         }},
        {"Menu : fin de l'entrée gérée, code de retour 2", [] {
             Parc parc;
             ServiceReservation service;
             uin::Annuaire annuaire;
             std::istringstream entree{"1\n"};
             std::ostringstream sortie;
             Menu menu{parc, service, annuaire, entree, sortie, temporaire("menu_test")};
             return menu.executer() == 2;
         }},
    };

    int echecs = 0;
    for (const auto& [nom, corps] : cas) {
        bool ok = false;
        try {
            ok = corps();
        } catch (const std::exception& e) {
            std::cout << "   (exception : " << e.what() << ")\n";
        }
        std::cout << (ok ? "[OK]     " : "[ECHEC]  ") << nom << '\n';
        if (!ok) {
            ++echecs;
        }
    }
    std::cout << (cas.size() - static_cast<std::size_t>(echecs)) << '/' << cas.size() << " cas réussis\n";
    return echecs == 0 ? 0 : 1;
}
