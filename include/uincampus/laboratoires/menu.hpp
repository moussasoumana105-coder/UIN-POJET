#pragma once
#include <chrono>
#include <filesystem>
#include <istream>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

#include "uincampus/annuaire.hpp"
#include "uincampus/laboratoires/creneau.hpp"
#include "uincampus/laboratoires/parc.hpp"
#include "uincampus/laboratoires/reservation.hpp"

namespace uin::laboratoires {

/// Menu interactif en mode texte (EF-C05). Les flux sont injectés : on peut donc le tester
/// avec des std::istringstream. Toute saisie invalide est redemandée ; la fin de l'entrée
/// (Ctrl+Z puis Entrée sous Windows, Ctrl+D ailleurs) est gérée proprement.
class Menu {
public:
    Menu(Parc& parc, ServiceReservation& reservations, Annuaire& annuaire, std::istream& entree,
         std::ostream& sortie, std::filesystem::path dossier);

    /// Boucle principale. @return 0 en fin normale, 2 si la saisie a été interrompue
    [[nodiscard]] int executer();

private:
    struct SaisieInterrompue {};

    std::string lire_ligne(std::string_view invite);
    std::string lire_texte(std::string_view invite);
    std::string lire_texte_optionnel(std::string_view invite);
    std::vector<std::string> lire_liste(std::string_view invite);
    int lire_entier(std::string_view invite, int minimum, int maximum);
    bool confirmer(std::string_view invite);
    Creneau lire_creneau();

    void afficher_menu();
    void ajouter_laboratoire();
    void ajouter_poste();
    void changer_etat_poste();
    void signaler_incident();
    void faire_avancer_incident();
    void reserver_laboratoire();
    void reserver_poste();
    void afficher_reservations();
    void exporter();
    void sauvegarder();
    void ajouter_etudiant();
    void ajouter_enseignant();
    void ajouter_ue();

    Parc& parc_;
    ServiceReservation& reservations_;
    Annuaire& annuaire_;
    std::istream& entree_;
    std::ostream& sortie_;
    std::filesystem::path dossier_;
};

}
