#pragma once
#include <stdexcept>
#include <string>
namespace uin {
class ErreurUIN : public std::runtime_error {
public:
    explicit ErreurUIN(const std::string& m) : std::runtime_error(m) {}
};
}