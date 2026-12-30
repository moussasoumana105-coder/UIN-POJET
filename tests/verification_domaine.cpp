#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "uincampus/laboratoires/parc.hpp"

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

Parc parc_de_depart() {
    Parc parc;
    parc.ajouter_laboratoire(Laboratoire{"LAB-A", {"g++", "cmake"}});
    parc.ajouter_poste("LAB-A", Poste{"PC-01"});
    parc.ajouter_poste("LAB-A", Poste{"PC-02", EtatPoste::disponible, "i5 16 Go", {"g++"}});
    return parc;
}

}

int main() {
    using Cas = std::pair<std::string, std::function<bool()>>;
    const std::vector<Cas> cas{
        {"Poste disponible réservable, poste en panne non réservable", [] {
             const Poste ok{"PC-01"};
             const Poste panne{"PC-02", EtatPoste::en_panne};
             return ok.est_reservable() && !panne.est_reservable() && panne.est_en_panne();
         }},
        {"ERREUR : identifiant vide refusé", [] {
             return lance<ErreurLaboratoire>([] { const Poste p{""}; static_cast<void>(p); });
         }},
        {"ERREUR : poste en double refusé dans le parc", [] {
             Parc parc = parc_de_depart();
             return lance<ErreurLaboratoire>([&] { parc.ajouter_poste("LAB-A", Poste{"PC-01"}); }) &&
                    parc.laboratoire("LAB-A").postes().size() == 2;
         }},
        {"Incident : cycle de vie et état du poste", [] {
             Parc parc = parc_de_depart();
             const int numero = parc.signaler_incident("PC-01", "Écran noir").id();
             const bool panne = parc.poste("PC-01").etat() == EtatPoste::en_panne;
             static_cast<void>(parc.faire_avancer_incident(numero));
             const bool maintenance = parc.poste("PC-01").etat() == EtatPoste::en_maintenance;
             static_cast<void>(parc.faire_avancer_incident(numero));
             const bool dispo = parc.poste("PC-01").etat() == EtatPoste::disponible;
             return panne && maintenance && dispo;
         }},
        {"ERREUR : faire avancer un incident déjà résolu", [] {
             Parc parc = parc_de_depart();
             const int numero = parc.signaler_incident("PC-01", "Clavier").id();
             static_cast<void>(parc.faire_avancer_incident(numero));
             static_cast<void>(parc.faire_avancer_incident(numero));
             return lance<ErreurLaboratoire>([&] { static_cast<void>(parc.faire_avancer_incident(numero)); });
         }},
        {"ERREUR : incident sur un poste inconnu refusé", [] {
             Parc parc = parc_de_depart();
             return lance<ErreurLaboratoire>(
                        [&] { static_cast<void>(parc.signaler_incident("PC-99", "Panne")); }) &&
                    parc.incidents().empty();
         }},
        {"Opérateurs == et << du poste", [] {
             const Poste a{"PC-01", EtatPoste::en_panne, "i5", {"g++"}};
             const Poste b{"PC-01", EtatPoste::en_panne, "i5", {"g++"}};
             const Poste c{"PC-01"};
             std::ostringstream texte;
             texte << a;
             return a == b && !(a == c) && texte.str().find("PC-01") != std::string::npos;
         }},
        {"Conversion texte <-> état du poste", [] {
             return etat_poste_depuis_texte("en_maintenance") == EtatPoste::en_maintenance &&
                    lance<ErreurLaboratoire>([] { static_cast<void>(etat_poste_depuis_texte("cassé")); });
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
