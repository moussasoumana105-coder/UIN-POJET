#include "uinlabo/laboratoire.hpp"
#include "uinlabo/persistence.hpp"
#include <exception>
#include <iostream>

int main() {
    using namespace labo;
    Laboratoire laboInfo("Labo Info 1", "Batiment B - Salle 102", 2);

    Poste p1("PC-01", "i5, 16 Go RAM, SSD");
    p1.installerLogiciel(Logiciel("gcc", "11.4.0", true));

    Poste p2("PC-02", "i5, 16 Go RAM, SSD", EtatPoste::EnMaintenance);
    p2.installerLogiciel(Logiciel("gcc", "11.4.0", true));

    Poste p3("PC-03", "i7, 32 Go RAM, SSD");
    p3.installerLogiciel(Logiciel("gcc", "11.4.0", true));

    laboInfo.ajouterPoste(p1);
    laboInfo.ajouterPoste(p2);

    std::cout << "Disponibles GCC >= 11.0.0 : "
              << laboInfo.postesDisponiblesAvecLogiciel("gcc", "11.0.0") << "\n";

    p2.changerEtat(EtatPoste::Disponible);
    std::cout << "PC-02 remis Disponible : "
              << laboInfo.postesDisponiblesAvecLogiciel("gcc", "11.0.0") << "\n";

    std::cout << "Retrait gcc sur PC-01 : " << p1.retirerLogiciel("gcc") << "\n";
    std::cout << "Suppression PC-02 : " << laboInfo.supprimerPoste("PC-02") << "\n";

    try {
        laboInfo.ajouterPoste(p3);
    } catch (const std::exception& e) {
        std::cout << "Capacite : " << e.what() << "\n";
    }

    try {
        const auto chemin = "/tmp/uin_labo_demo.json";
        sauvegarderLaboratoireJson(laboInfo, chemin);
        Laboratoire relue = chargerLaboratoireJson(chemin);
        std::cout << "Recharge JSON : " << relue.nom()
                  << " (" << relue.salle() << ")\n";
    } catch (const std::exception& e) {
        std::cout << "Erreur JSON : " << e.what() << "\n";
    }
    return 0;
}
