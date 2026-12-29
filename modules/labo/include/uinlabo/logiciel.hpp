#pragma once
#include <string>
#include <string_view>

namespace labo {

class Logiciel {
public:
    Logiciel(std::string nom, std::string version, bool licenceValide = true);
    const std::string& nom() const noexcept { return nom_; }
    const std::string& version() const noexcept { return version_; }
    bool licenceValide() const noexcept { return licenceValide_; }
    void definirVersion(std::string version);
private:
    std::string nom_, version_;
    bool licenceValide_{true};
};

bool correspondLogiciel(const Logiciel& l, std::string_view nom, std::string_view minVer = {});
} // namespace labo
