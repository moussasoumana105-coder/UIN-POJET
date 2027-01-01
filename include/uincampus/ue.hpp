#pragma once
#include <string>
#include <utility>
#include <vector>

#include "uincampus/erreur.hpp"

namespace uin {

/// Unité d'enseignement, avec les logiciels dont elle a besoin en séance de TP.
/// Invariant : le code et l'intitulé ne sont jamais vides.
class UE {
public:
    /// @throws ErreurUIN si le code ou l'intitulé est vide
    UE(std::string code, std::string intitule, std::vector<std::string> logiciels_requis = {})
        : code_{std::move(code)}, intitule_{std::move(intitule)}, logiciels_{std::move(logiciels_requis)} {
        if (code_.empty() || intitule_.empty()) {
            throw ErreurUIN("Une UE doit avoir un code et un intitulé");
        }
    }

    [[nodiscard]] const std::string& code() const noexcept { return code_; }
    [[nodiscard]] const std::string& intitule() const noexcept { return intitule_; }
    [[nodiscard]] const std::vector<std::string>& logiciels_requis() const noexcept { return logiciels_; }

private:
    std::string code_;
    std::string intitule_;
    std::vector<std::string> logiciels_;
};

}
