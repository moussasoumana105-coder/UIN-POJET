#pragma once
#include <string>

#include "uincampus/erreur.hpp"

namespace uin::laboratoires {

/// Erreur métier du domaine : identifiant invalide, doublon, ressource inconnue,
/// transition d'état interdite.
class ErreurLaboratoire : public uin::ErreurUIN {
public:
    explicit ErreurLaboratoire(const std::string& message) : ErreurUIN(message) {}
};

}
