#pragma once

#include "uincampus/erreurs.hpp"
#include <cstddef>
#include <sstream>
#include <string>
#include <string_view>

namespace uin::laboratoires {

inline void fmt_append(std::ostringstream& oss, std::string_view pattern, std::size_t& pos) {
    auto placeholder = pattern.find("{}", pos);
    if (placeholder == std::string_view::npos) {
        oss << pattern.substr(pos);
        pos = pattern.size();
        return;
    }
    oss << pattern.substr(pos, placeholder - pos);
    pos = placeholder + 2;
}

template <typename... Args>
inline std::string fmt_msg(std::string_view pattern, const Args&... args) {
    std::ostringstream oss;
    std::size_t pos = 0;
    ((fmt_append(oss, pattern, pos), oss << args), ...);
    oss << pattern.substr(pos);
    return oss.str();
}

/// Erreur métier du domaine : identifiant invalide, doublon, ressource inconnue,
/// transition d'état interdite.
class ErreurLaboratoire : public uin::ErreurUIN {
public:
    explicit ErreurLaboratoire(const std::string& message) : uin::ErreurUIN(message) {}
};

} // namespace uin::laboratoires

namespace uincampus::laboratoires {
using uin::laboratoires::ErreurLaboratoire;
using uin::laboratoires::fmt_append;
using uin::laboratoires::fmt_msg;
} // namespace uincampus::laboratoires
