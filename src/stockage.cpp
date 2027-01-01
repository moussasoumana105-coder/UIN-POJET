#include "uincampus/laboratoires/stockage.hpp"

#include <charconv>
#include <format>
#include <fstream>
#include <sstream>
#include <string_view>

namespace uin::laboratoires {

namespace {

constexpr std::string_view en_tete = "version;1";

std::vector<std::string> decouper(const std::string& texte, char separateur) {
    std::vector<std::string> champs;
    std::size_t debut = 0;
    while (true) {
        const auto fin = texte.find(separateur, debut);
        if (fin == std::string::npos) {
            champs.push_back(texte.substr(debut));
            return champs;
        }
        champs.push_back(texte.substr(debut, fin - debut));
        debut = fin + 1;
    }
}

std::vector<std::string> lire_liste(const std::string& texte) {
    if (texte.empty()) {
        return {};
    }
    return decouper(texte, '|');
}

std::string joindre(const std::vector<std::string>& elements) {
    std::string resultat;
    for (const auto& element : elements) {
        resultat += (resultat.empty() ? "" : "|") + element;
    }
    return resultat;
}

const std::string& verifie(const std::string& texte) {
    if (texte.find_first_of(";|\n\r") != std::string::npos) {
        throw ErreurStockage(
            std::format("Le texte « {} » contient un caractère interdit (« ; », « | » ou saut de ligne)", texte));
    }
    return texte;
}

const std::vector<std::string>& verifie(const std::vector<std::string>& textes) {
    for (const auto& texte : textes) {
        static_cast<void>(verifie(texte));
    }
    return textes;
}

int lire_entier(const std::string& texte) {
    int valeur{};
    const auto [fin, code] = std::from_chars(texte.data(), texte.data() + texte.size(), valeur);
    if (code != std::errc{} || fin != texte.data() + texte.size()) {
        throw ErreurStockage(std::format("nombre invalide « {} »", texte));
    }
    return valeur;
}

[[noreturn]] void echec(const std::filesystem::path& chemin, int ligne, const std::string& cause) {
    throw ErreurStockage(std::format("{} ligne {} : {}", chemin.string(), ligne, cause));
}

}

void sauvegarder_parc(const Parc& parc, const std::filesystem::path& chemin) {
    std::ostringstream contenu;
    contenu << en_tete << '\n';
    for (const auto& labo : parc.laboratoires()) {
        contenu << "laboratoire;" << verifie(labo.id()) << ';' << joindre(verifie(labo.logiciels())) << '\n';
        for (const auto& poste : labo.postes()) {
            contenu << "poste;" << labo.id() << ';' << verifie(poste.id()) << ';' << vers_texte(poste.etat())
                    << ';' << verifie(poste.caracteristiques()) << ';' << joindre(verifie(poste.logiciels()))
                    << '\n';
        }
    }
    for (const auto& incident : parc.incidents()) {
        contenu << "incident;" << incident.id() << ';' << incident.poste_id() << ';' << vers_texte(incident.etat())
                << ';' << verifie(incident.description()) << '\n';
    }

    std::ofstream sortie{chemin};
    if (!sortie) {
        throw ErreurStockage(std::format("Impossible d'écrire le fichier {}", chemin.string()));
    }
    sortie << contenu.str();
}

Parc charger_parc(const std::filesystem::path& chemin) {
    std::ifstream entree{chemin};
    if (!entree) {
        throw ErreurStockage(std::format("Impossible d'ouvrir le fichier {}", chemin.string()));
    }
    Parc parc;
    std::string texte;
    int ligne = 0;
    while (std::getline(entree, texte)) {
        ++ligne;
        if (!texte.empty() && texte.back() == '\r') {
            texte.pop_back();
        }
        if (ligne == 1) {
            if (texte != en_tete) {
                echec(chemin, ligne, "en-tête « version;1 » attendu");
            }
            continue;
        }
        if (texte.empty()) {
            continue;
        }
        const auto c = decouper(texte, ';');
        try {
            if (c[0] == "laboratoire" && c.size() == 3) {
                parc.ajouter_laboratoire(Laboratoire{c[1], lire_liste(c[2])});
            } else if (c[0] == "poste" && c.size() == 6) {
                parc.ajouter_poste(c[1], Poste{c[2], etat_poste_depuis_texte(c[3]), c[4], lire_liste(c[5])});
            } else if (c[0] == "incident" && c.size() == 5) {
                parc.restaurer_incident(
                    Incident{lire_entier(c[1]), c[2], c[4], etat_incident_depuis_texte(c[3])});
            } else {
                throw ErreurStockage("type de ligne ou nombre de champs invalide");
            }
        } catch (const uin::ErreurUIN& erreur) {
            echec(chemin, ligne, erreur.what());
        }
    }
    if (ligne == 0) {
        throw ErreurStockage(std::format("{} : fichier vide", chemin.string()));
    }
    return parc;
}

void sauvegarder_annuaire(const Annuaire& annuaire, const std::filesystem::path& chemin) {
    std::ostringstream contenu;
    contenu << en_tete << '\n';
    for (const auto& etudiant : annuaire.etudiants()) {
        contenu << "etudiant;" << verifie(etudiant.id()) << ';' << verifie(etudiant.nom()) << '\n';
    }
    for (const auto& enseignant : annuaire.enseignants()) {
        contenu << "enseignant;" << verifie(enseignant.id()) << ';' << verifie(enseignant.nom()) << '\n';
    }
    for (const auto& ue : annuaire.ues()) {
        contenu << "ue;" << verifie(ue.code()) << ';' << verifie(ue.intitule()) << ';'
                << joindre(verifie(ue.logiciels_requis())) << '\n';
    }

    std::ofstream sortie{chemin};
    if (!sortie) {
        throw ErreurStockage(std::format("Impossible d'écrire le fichier {}", chemin.string()));
    }
    sortie << contenu.str();
}

Annuaire charger_annuaire(const std::filesystem::path& chemin) {
    std::ifstream entree{chemin};
    if (!entree) {
        throw ErreurStockage(std::format("Impossible d'ouvrir le fichier {}", chemin.string()));
    }
    Annuaire annuaire;
    std::string texte;
    int ligne = 0;
    while (std::getline(entree, texte)) {
        ++ligne;
        if (!texte.empty() && texte.back() == '\r') {
            texte.pop_back();
        }
        if (ligne == 1) {
            if (texte != en_tete) {
                echec(chemin, ligne, "en-tête « version;1 » attendu");
            }
            continue;
        }
        if (texte.empty()) {
            continue;
        }
        const auto c = decouper(texte, ';');
        try {
            if (c[0] == "etudiant" && c.size() == 3) {
                annuaire.ajouter(Etudiant{c[1], c[2]});
            } else if (c[0] == "enseignant" && c.size() == 3) {
                annuaire.ajouter(Enseignant{c[1], c[2]});
            } else if (c[0] == "ue" && c.size() == 4) {
                annuaire.ajouter(UE{c[1], c[2], lire_liste(c[3])});
            } else {
                throw ErreurStockage("type de ligne ou nombre de champs invalide");
            }
        } catch (const uin::ErreurUIN& erreur) {
            echec(chemin, ligne, erreur.what());
        }
    }
    if (ligne == 0) {
        throw ErreurStockage(std::format("{} : fichier vide", chemin.string()));
    }
    return annuaire;
}

void verifier_references(const Parc& parc, const std::vector<Reservation>& reservations,
                         const std::filesystem::path& chemin) {
    int numero = 0;
    for (const auto& reservation : reservations) {
        ++numero;
        try {
            if (reservation.type() == TypeRessource::poste) {
                static_cast<void>(parc.poste(reservation.ressource()));
            } else {
                static_cast<void>(parc.laboratoire(reservation.ressource()));
            }
        } catch (const ErreurLaboratoire& erreur) {
            throw ErreurStockage(std::format("{} réservation n°{} : {}", chemin.string(), numero, erreur.what()));
        }
    }
}

}
