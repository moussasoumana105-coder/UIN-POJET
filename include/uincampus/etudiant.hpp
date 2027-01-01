#pragma once
#include <string>
#include <utility>

#include "uincampus/personne.hpp"

namespace uin {

/// Étudiant du campus, identifié par son matricule.
class Etudiant final : public Personne {
public:
    /// @throws ErreurUIN si le matricule ou le nom est vide
    Etudiant(std::string matricule, std::string nom) : Personne{std::move(matricule), std::move(nom)} {}

    [[nodiscard]] const std::string& matricule() const noexcept { return id(); }
    [[nodiscard]] std::string role() const override { return "étudiant"; }
};

}
