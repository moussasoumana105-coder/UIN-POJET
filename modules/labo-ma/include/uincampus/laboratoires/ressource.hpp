#pragma once
#include <string>
#include <utility>

#include "uincampus/laboratoires/erreurs_domaine.hpp"

namespace uin::laboratoires {

/// Ressource du parc que l'on peut réserver (laboratoire ou poste).
/// Classe de base abstraite (ET-14) : destructeur virtuel, copie réservée aux classes dérivées.
/// Invariant : l'identifiant n'est jamais vide.
class Ressource {
public:
    virtual ~Ressource() = default;

    [[nodiscard]] const std::string& id() const noexcept { return id_; }
    [[nodiscard]] virtual std::string description() const = 0;
    [[nodiscard]] virtual bool est_reservable() const noexcept = 0;

protected:
    /// @throws ErreurLaboratoire si l'identifiant est vide
    explicit Ressource(std::string id) : id_{std::move(id)} {
        if (id_.empty()) {
            throw ErreurLaboratoire("Identifiant de ressource vide");
        }
    }
    Ressource(const Ressource&) = default;
    Ressource(Ressource&&) noexcept = default;
    Ressource& operator=(const Ressource&) = default;
    Ressource& operator=(Ressource&&) noexcept = default;

private:
    std::string id_;
};

}
