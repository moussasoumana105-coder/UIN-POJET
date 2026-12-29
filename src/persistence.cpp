#include "uinlabo/persistence.hpp"
#include "uinlabo/erreurs.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <utility>

namespace labo {
namespace {
const char* etatToStr(EtatPoste e) noexcept {
    if (e == EtatPoste::EnMaintenance) return "EnMaintenance";
    if (e == EtatPoste::HorsService) return "HorsService";
    return "Disponible";
}
EtatPoste strToEtat(const std::string& s) {
    if (s == "Disponible") return EtatPoste::Disponible;
    if (s == "EnMaintenance") return EtatPoste::EnMaintenance;
    if (s == "HorsService") return EtatPoste::HorsService;
    throw ErreurValidation{"Etat inconnu : " + s};
}
std::string extractJsonString(const std::string& src, std::size_t& pos) {
    auto q1 = src.find('"', pos);
    if (q1 == std::string::npos) throw ErreurFichier{"JSON invalide"};
    auto q2 = src.find('"', q1 + 1);
    if (q2 == std::string::npos) throw ErreurFichier{"Chaine JSON non terminee"};
    pos = q2 + 1;
    return src.substr(q1 + 1, q2 - q1 - 1);
}
} // namespace
void sauvegarderLaboratoireJson(const Laboratoire& lab, const std::filesystem::path& chemin) {
    std::ofstream out(chemin);
    if (!out) throw ErreurFichier{"Ecriture impossible : " + chemin.string()};
    out << "{\n  \"nom\": \"" << lab.nom() << "\",\n"
        << "  \"salle\": \"" << lab.salle() << "\",\n"
        << "  \"capacite\": " << lab.capacite() << ",\n  \"postes\": [";
    for (std::size_t pi = 0; pi < lab.postes().size(); ++pi) {
        const auto& p = lab.postes()[pi];
        out << (pi ? "," : "") << "\n    {\"code\": \"" << p.code()
            << "\", \"specifications\": \"" << p.specifications()
            << "\", \"etat\": \"" << etatToStr(p.etat()) << "\", \"logiciels\": [";
        for (std::size_t li = 0; li < p.logiciels().size(); ++li) {
            const auto& l = p.logiciels()[li];
            out << (li ? ", " : "") << "{\"nom\": \"" << l.nom()
                << "\", \"version\": \"" << l.version()
                << "\", \"licenceValide\": " << (l.licenceValide() ? "true" : "false") << "}";
        }
        out << "]}";
    }
    out << "\n  ]\n}\n";
}

Laboratoire chargerLaboratoireJson(const std::filesystem::path& chemin) {
    std::ifstream in(chemin);
    if (!in) throw ErreurFichier{"Lecture impossible : " + chemin.string()};
    std::ostringstream buf; buf << in.rdbuf();
    const std::string src = buf.str();
    std::size_t pos = 0;
    std::string nom, salle;
    auto kNom = src.find("\"nom\"");
    if (kNom != std::string::npos) { pos = src.find(':', kNom) + 1; nom = extractJsonString(src, pos); }
    auto kSalle = src.find("\"salle\"");
    if (kSalle != std::string::npos) { pos = src.find(':', kSalle) + 1; salle = extractJsonString(src, pos); }
    std::size_t cap = 0;
    auto kCap = src.find("\"capacite\"");
    if (kCap != std::string::npos) {
        auto c = src.find(':', kCap);
        if (c != std::string::npos) {
            std::size_t i = c + 1;
            while (i < src.size() && (src[i] == ' ' || src[i] == '\t' || src[i] == '\n')) ++i;
            while (i < src.size() && src[i] >= '0' && src[i] <= '9') {
                cap = cap * 10 + static_cast<std::size_t>(src[i] - '0');
                ++i;
            }
        }
    }
    Laboratoire lab(nom, salle, cap);
    std::size_t pPos = src.find("\"postes\"");
    while (pPos != std::string::npos && (pPos = src.find("\"code\"", pPos)) != std::string::npos) {
        pos = src.find(':', pPos) + 1;
        std::string code = extractJsonString(src, pos), specs, etat = "Disponible";
        auto kSpec = src.find("\"specifications\"", pos);
        auto nextCode = src.find("\"code\"", pos);
        if (kSpec != std::string::npos && (nextCode == std::string::npos || kSpec < nextCode)) {
            pos = src.find(':', kSpec) + 1; specs = extractJsonString(src, pos);
        }
        auto kEtat = src.find("\"etat\"", pos);
        if (kEtat != std::string::npos && (nextCode == std::string::npos || kEtat < nextCode)) {
            pos = src.find(':', kEtat) + 1; etat = extractJsonString(src, pos);
        }
        Poste poste(code, specs, strToEtat(etat));
        auto kLogs = src.find("\"logiciels\"", pos);
        auto endLogs = src.find(']', kLogs == std::string::npos ? pos : kLogs);
        std::size_t lPos = kLogs;
        while (lPos != std::string::npos && lPos < endLogs) {
            auto kLnom = src.find("\"nom\"", lPos);
            if (kLnom == std::string::npos || kLnom > endLogs) break;
            pos = src.find(':', kLnom) + 1;
            std::string lnom = extractJsonString(src, pos), lver;
            auto kLver = src.find("\"version\"", pos);
            if (kLver != std::string::npos && kLver < endLogs) {
                pos = src.find(':', kLver) + 1; lver = extractJsonString(src, pos);
            }
            bool lic = true;
            auto kLic = src.find("\"licenceValide\"", pos);
            if (kLic != std::string::npos && kLic < endLogs)
                lic = (src.find("false", kLic) > src.find(',', kLic));
            poste.installerLogiciel(Logiciel(lnom, lver, lic));
            lPos = pos;
        }
        lab.ajouterPoste(std::move(poste));
        pPos = pos;
    }
    return lab;
}
} // namespace labo






























