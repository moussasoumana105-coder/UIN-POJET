#pragma once
#include <chrono>
#include "uincampus/laboratoires/exceptions.hpp"
namespace uin::laboratoires {

/// Créneau horaire d'une journée.
/// Invariant : debut < fin (créneaux adjacents = pas de chevauchement).
class Creneau {
public:
    Creneau(std::chrono::sys_days jour, std::chrono::minutes debut, std::chrono::minutes fin)
        : jour_{jour}, debut_{debut}, fin_{fin} {
        if (debut_ >= fin_)
            throw ErreurReservation("Créneau invalide : le début doit précéder la fin");
    }
    [[nodiscard]] std::chrono::sys_days jour() const noexcept { return jour_; }
    [[nodiscard]] std::chrono::minutes debut() const noexcept { return debut_; }
    [[nodiscard]] std::chrono::minutes fin() const noexcept { return fin_; }

    [[nodiscard]] bool chevauche(const Creneau& a) const noexcept {
        return jour_ == a.jour_ && debut_ < a.fin_ && a.debut_ < fin_;
    }
    [[nodiscard]] int semaine() const noexcept {
        return static_cast<int>((jour_.time_since_epoch().count() + 3) / 7);
    }
    [[nodiscard]] bool operator==(const Creneau&) const = default;
private:
    std::chrono::sys_days jour_;
    std::chrono::minutes debut_;
    std::chrono::minutes fin_;
};
}
