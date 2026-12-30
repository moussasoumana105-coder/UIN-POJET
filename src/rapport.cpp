#include "uincampus/laboratoires/rapport.hpp"

#include <algorithm>
#include <format>
#include <fstream>
#include <map>
#include <string>

#include "uincampus/laboratoires/stockage.hpp"

namespace uin::laboratoires {

namespace {

std::string joindre(const std::vector<std::string>& elements, const std::string& separateur) {
    std::string resultat;
    for (const auto& element : elements) {
        resultat += (resultat.empty() ? "" : separateur) + element;
    }
    return resultat;
}

std::string champ_csv(const std::string& texte) {
    if (texte.find_first_of(";\"\n") == std::string::npos) {
        return texte;
    }
    std::string resultat{"\""};
    for (const char c : texte) {
        resultat += (c == '"') ? std::string{"\"\""} : std::string(1, c);
    }
    return resultat + "\"";
}

}

void afficher_inventaire(std::ostream& sortie, const Parc& parc) {
    if (parc.laboratoires().empty()) {
        sortie << "Aucun laboratoire enregistré.\n";
        return;
    }
    for (const auto& labo : parc.laboratoires()) {
        sortie << labo.description() << '\n';
        sortie << "  Logiciels : " << (labo.logiciels().empty() ? "aucun" : joindre(labo.logiciels(), ", "))
               << '\n';
        for (const auto& poste : labo.postes()) {
            sortie << "  - " << poste << '\n';
        }
    }
}

void afficher_statistiques_incidents(std::ostream& sortie, const Parc& parc) {
    const auto& incidents = parc.incidents();
    const auto compter = [&](EtatIncident etat) {
        return std::ranges::count_if(incidents, [&](const Incident& i) { return i.etat() == etat; });
    };
    sortie << std::format("Incidents : {} au total\n", incidents.size());
    sortie << std::format("  signalés : {}\n  en cours : {}\n  résolus  : {}\n", compter(EtatIncident::signale),
                          compter(EtatIncident::en_cours), compter(EtatIncident::resolu));
    std::map<std::string, int> par_poste;
    for (const auto& incident : incidents) {
        ++par_poste[incident.poste_id()];
    }
    if (!par_poste.empty()) {
        sortie << "Par poste :\n";
        for (const auto& [poste, nombre] : par_poste) {
            sortie << std::format("  {} : {}\n", poste, nombre);
        }
    }
}

void exporter_inventaire_csv(const Parc& parc, const std::filesystem::path& chemin) {
    std::ofstream sortie{chemin};
    if (!sortie) {
        throw ErreurStockage(std::format("Impossible d'écrire le fichier {}", chemin.string()));
    }
    sortie << "\xEF\xBB\xBF" << "laboratoire;poste;etat;caracteristiques;logiciels\n";
    for (const auto& labo : parc.laboratoires()) {
        for (const auto& poste : labo.postes()) {
            sortie << champ_csv(labo.id()) << ';' << champ_csv(poste.id()) << ';' << vers_texte(poste.etat()) << ';'
                   << champ_csv(poste.caracteristiques()) << ';' << champ_csv(joindre(poste.logiciels(), ", "))
                   << '\n';
        }
    }
}

}
