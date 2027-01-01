#pragma once
#include <string>
#include <utility>

#include "uincampus/erreur.hpp"

namespace uin {

/// Personne du campus (socle minimal construit par l'équipe).
/// Classe de base abstraite : destructeur virtuel, copie réservée aux classes dérivées.
/// Invariant : l'identifiant et le nom ne sont jamais vides.
class Personne {
public:
    virtual ~Personne() = default;

    [[nodiscard]] const std::string& id() const noexcept { return id_; }
    [[nodiscard]] const std::string& nom() const noexcept { return nom_; }
    [[nodiscard]] virtual std::string role() const = 0;

protected:
    /// @throws ErreurUIN si l'identifiant ou le nom est vide
    Personne(std::string id, std::string nom) : id_{std::move(id)}, nom_{std::move(nom)} {
        if (id_.empty() || nom_.empty()) {
            throw ErreurUIN("Une personne doit avoir un identifiant et un nom");
        }
    }
    Personne(const Personne&) = default;
    Personne(Personne&&) noexcept = default;
    Personne& operator=(const Personne&) = default;
    Personne& operator=(Personne&&) noexcept = default;

private:
    std::string id_;
    std::string nom_;
};

}
