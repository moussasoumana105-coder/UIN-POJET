#pragma once
#include <string>
#include <utility>

#include "uincampus/personne.hpp"

namespace uin {

/// Enseignant du campus, identifié par son identifiant d'enseignant.
class Enseignant final : public Personne {
public:
    /// @throws ErreurUIN si l'identifiant ou le nom est vide
    Enseignant(std::string identifiant, std::string nom) : Personne{std::move(identifiant), std::move(nom)} {}

    [[nodiscard]] std::string role() const override { return "enseignant"; }
};

}
