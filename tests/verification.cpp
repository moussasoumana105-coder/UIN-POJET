#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include "uincampus/laboratoires/reservation.hpp"

using namespace std::chrono_literals;
using namespace uin::laboratoires;

namespace {
template <typename Exception, typename Action>
bool lance(Action&& action) {
    try { action(); }
    catch (const Exception&) { return true; }
    catch (...) { return false; }
    return false;
}
Creneau creneau(unsigned jour, std::chrono::minutes debut, std::chrono::minutes fin) {
    return Creneau{std::chrono::sys_days{2026y / 12 / std::chrono::day{jour}}, debut, fin};
}
}

int main() {
    using Cas = std::pair<std::string, std::function<bool()>>;
    const std::vector<Cas> cas{
        {"Réservation valide d'un poste", [] {
             ServiceReservation s;
             s.reserver_poste(Poste{"PC-01"}, "E001", creneau(21, 8h, 10h));
             return s.reservations().size() == 1;
         }},
        {"Créneaux adjacents (fin 10 h, début 10 h) acceptés", [] {
             ServiceReservation s;
             s.reserver_poste(Poste{"PC-01"}, "E001", creneau(21, 8h, 10h));
             s.reserver_poste(Poste{"PC-01"}, "E002", creneau(21, 10h, 12h));
             return s.reservations().size() == 2;
         }},
        {"ERREUR : chevauchement partiel refusé", [] {
             ServiceReservation s;
             s.reserver_poste(Poste{"PC-01"}, "E001", creneau(21, 8h, 10h));
             return lance<ConflitReservation>([&] {
                        s.reserver_poste(Poste{"PC-01"}, "E002", creneau(21, 9h, 11h)); }) &&
                    s.reservations().size() == 1;
         }},
        {"ERREUR : quota atteint exactement", [] {
             ServiceReservation s{4};
             for (unsigned j = 21; j <= 24; ++j)
                 s.reserver_poste(Poste{"PC-01"}, "E001", creneau(j, 8h, 10h));
             const bool refuse = lance<QuotaDepasse>([&] {
                 s.reserver_poste(Poste{"PC-01"}, "E001", creneau(25, 8h, 10h)); });
             s.reserver_poste(Poste{"PC-01"}, "E001", creneau(28, 8h, 10h));  // semaine suivante
             return refuse && s.reservations().size() == 5;
         }},
        {"ERREUR : poste en panne refusé", [] {
             ServiceReservation s;
             return lance<PosteIndisponible>([&] {
                 s.reserver_poste(Poste{"PC-09", uin::laboratoires::EtatPoste::en_panne}, "E001", creneau(21, 8h, 10h)); });
         }},
        {"ERREUR : logiciels manquants refusés", [] {
             ServiceReservation s;
             const Laboratoire labo{"LAB-A", {"g++", "cmake"}};
             const bool refuse = lance<LogicielsManquants>([&] {
                 s.reserver_laboratoire(labo, "ENS01", {"g++", "mysql"}, creneau(21, 8h, 10h)); });
             s.reserver_laboratoire(labo, "ENS01", {"g++", "cmake"}, creneau(21, 8h, 10h));
             return refuse && s.reservations().size() == 1;
         }},
        {"Aller-retour par fichier CSV", [] {
             ServiceReservation s;
             s.reserver_poste(Poste{"PC-01"}, "E001", creneau(21, 8h, 10h));
             s.reserver_laboratoire(Laboratoire{"LAB-A", {}}, "ENS01", {}, creneau(22, 14h, 16h));
             const auto p = std::filesystem::temp_directory_path() / "reservations_test.csv";
             sauvegarder_csv(s.reservations(), p);
             const auto relues = charger_csv(p);
             std::filesystem::remove(p);
             return relues == s.reservations();
         }},
        {"ERREUR : fichier corrompu refusé", [] {
             const auto p = std::filesystem::temp_directory_path() / "reservations_corrompu.csv";
             { std::ofstream o{p};
               o << "type;ressource;demandeur;jour;debut;fin\nposte;PC-01;E001;abc;480;600\n"; }
             const bool refuse = lance<ErreurReservation>([&] { (void)charger_csv(p); });
             std::filesystem::remove(p);
             return refuse;
         }},
    };

    int echecs = 0;
    for (const auto& [nom, corps] : cas) {
        bool ok = false;
        try { ok = corps(); }
        catch (const std::exception& e) { std::cout << "   (exception : " << e.what() << ")\n"; }
        std::cout << (ok ? "[OK]     " : "[ÉCHEC] ") << nom << '\n';
        if (!ok) ++echecs;
    }
    std::cout << (cas.size() - static_cast<std::size_t>(echecs)) << '/' << cas.size()
              << " cas réussis\n";
    return echecs == 0 ? 0 : 1;
}
