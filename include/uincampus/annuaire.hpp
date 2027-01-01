#pragma once
#include <algorithm>
#include <format>
#include <string>
#include <utility>
#include <vector>

#include "uincampus/enseignant.hpp"
#include "uincampus/erreur.hpp"
#include "uincampus/etudiant.hpp"
#include "uincampus/ue.hpp"

namespace uin {

/// Registre des étudiants, des enseignants et des UE (socle minimal).
/// Les autres modules désignent ces objets par leur identifiant : ils les cherchent ici.
/// Invariant : deux étudiants, deux enseignants ou deux UE n'ont jamais le même identifiant.
class Annuaire {
public:
    /// @throws ErreurUIN si le matricule existe déjà
    void ajouter(Etudiant etudiant) {
        if (existe(etudiants_, etudiant.id())) {
            throw ErreurUIN(std::format("L'étudiant {} existe déjà", etudiant.id()));
        }
        etudiants_.push_back(std::move(etudiant));
    }

    /// @throws ErreurUIN si l'identifiant existe déjà
    void ajouter(Enseignant enseignant) {
        if (existe(enseignants_, enseignant.id())) {
            throw ErreurUIN(std::format("L'enseignant {} existe déjà", enseignant.id()));
        }
        enseignants_.push_back(std::move(enseignant));
    }

    /// @throws ErreurUIN si le code existe déjà
    void ajouter(UE ue) {
        if (std::ranges::any_of(ues_, [&](const UE& autre) { return autre.code() == ue.code(); })) {
            throw ErreurUIN(std::format("L'UE {} existe déjà", ue.code()));
        }
        ues_.push_back(std::move(ue));
    }

    /// @throws ErreurUIN si le matricule est inconnu
    [[nodiscard]] const Etudiant& etudiant(const std::string& matricule) const {
        return trouver(etudiants_, matricule, "Étudiant");
    }

    /// @throws ErreurUIN si l'identifiant est inconnu
    [[nodiscard]] const Enseignant& enseignant(const std::string& identifiant) const {
        return trouver(enseignants_, identifiant, "Enseignant");
    }

    /// @throws ErreurUIN si le code est inconnu
    [[nodiscard]] const UE& ue(const std::string& code) const {
        const auto it = std::ranges::find_if(ues_, [&](const UE& u) { return u.code() == code; });
        if (it == ues_.end()) {
            throw ErreurUIN(std::format("UE inconnue : {}", code));
        }
        return *it;
    }

    [[nodiscard]] const std::vector<Etudiant>& etudiants() const noexcept { return etudiants_; }
    [[nodiscard]] const std::vector<Enseignant>& enseignants() const noexcept { return enseignants_; }
    [[nodiscard]] const std::vector<UE>& ues() const noexcept { return ues_; }

private:
    template <typename Personnes>
    static bool existe(const Personnes& personnes, const std::string& id) {
        return std::ranges::any_of(personnes, [&](const auto& p) { return p.id() == id; });
    }

    template <typename Personnes>
    static const typename Personnes::value_type& trouver(const Personnes& personnes, const std::string& id,
                                                         const char* genre) {
        const auto it = std::ranges::find_if(personnes, [&](const auto& p) { return p.id() == id; });
        if (it == personnes.end()) {
            throw ErreurUIN(std::format("{} inconnu : {}", genre, id));
        }
        return *it;
    }

    std::vector<Etudiant> etudiants_;
    std::vector<Enseignant> enseignants_;
    std::vector<UE> ues_;
};

}
