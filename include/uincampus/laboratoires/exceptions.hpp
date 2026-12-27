#pragma once
#include <string>
#include "uincampus/erreur.hpp"
namespace uin::laboratoires {
class ErreurReservation : public uin::ErreurUIN {
public:
    explicit ErreurReservation(const std::string& m) : ErreurUIN(m) {}
};
class ConflitReservation : public ErreurReservation {
public:
    explicit ConflitReservation(const std::string& m) : ErreurReservation(m) {}
};
class QuotaDepasse : public ErreurReservation {
public:
    explicit QuotaDepasse(const std::string& m) : ErreurReservation(m) {}
};
class PosteIndisponible : public ErreurReservation {
public:
    explicit PosteIndisponible(const std::string& m) : ErreurReservation(m) {}
};
class LogicielsManquants : public ErreurReservation {
public:
    explicit LogicielsManquants(const std::string& m) : ErreurReservation(m) {}
};
}
