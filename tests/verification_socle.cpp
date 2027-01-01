#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "uincampus/annuaire.hpp"
#include "uincampus/enseignant.hpp"
#include "uincampus/erreur.hpp"
#include "uincampus/etudiant.hpp"
#include "uincampus/personne.hpp"
#include "uincampus/ue.hpp"

using namespace uin;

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

}

int main() {
    using Cas = std::pair<std::string, std::function<bool()>>;
    const std::vector<Cas> cas{
        {"Une personne sans identifiant ou sans nom est refusée", [] {
             return lance<ErreurUIN>([] { Etudiant e{"", "Awa"}; }) &&
                    lance<ErreurUIN>([] { Enseignant e{"ENS-1", ""}; });
         }},
        {"Polymorphisme : role() selon le type réel", [] {
             const Etudiant etudiant{"E001", "Awa"};
             const Enseignant enseignant{"ENS-1", "Dr Moussa"};
             const Personne& a = etudiant;
             const Personne& b = enseignant;
             return a.role() == "étudiant" && b.role() == "enseignant" && a.id() == "E001";
         }},
        {"UE : code et intitulé obligatoires, logiciels conservés", [] {
             const UE ue{"INF101", "Programmation", {"g++", "cmake"}};
             return lance<ErreurUIN>([] { UE u{"", "x"}; }) && lance<ErreurUIN>([] { UE u{"X", ""}; }) &&
                    ue.logiciels_requis().size() == 2;
         }},
        {"Annuaire : doublon refusé", [] {
             Annuaire annuaire;
             annuaire.ajouter(Etudiant{"E001", "Awa"});
             annuaire.ajouter(UE{"INF101", "Programmation"});
             return lance<ErreurUIN>([&] { annuaire.ajouter(Etudiant{"E001", "Autre"}); }) &&
                    lance<ErreurUIN>([&] { annuaire.ajouter(UE{"INF101", "Autre"}); }) &&
                    annuaire.etudiants().size() == 1;
         }},
        {"Annuaire : recherche d'un inconnu refusée, d'un connu réussie", [] {
             Annuaire annuaire;
             annuaire.ajouter(Enseignant{"ENS-1", "Dr Moussa"});
             return annuaire.enseignant("ENS-1").nom() == "Dr Moussa" &&
                    lance<ErreurUIN>([&] { static_cast<void>(annuaire.etudiant("E999")); }) &&
                    lance<ErreurUIN>([&] { static_cast<void>(annuaire.ue("ZZZ")); });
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
        std::cout << (ok ? "[OK]   " : "[ECHEC] ") << nom << '\n';
        if (!ok) {
            ++echecs;
        }
    }
    std::cout << (cas.size() - static_cast<std::size_t>(echecs)) << '/' << cas.size() << " cas réussis\n";
    return echecs == 0 ? 0 : 1;
}
