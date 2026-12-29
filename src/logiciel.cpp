#include "uinlabo/logiciel.hpp"
#include "uinlabo/erreurs.hpp"
#include <utility>

namespace labo {

Logiciel::Logiciel(std::string nom, std::string version, bool licenceValide)
    : nom_(std::move(nom)), version_(std::move(version)), licenceValide_(licenceValide)
{
    if (nom_.empty()) {
        throw ErreurValidation{"Le nom du logiciel ne peut pas etre vide"};
    }
    if (version_.empty()) {
        throw ErreurValidation{"La version du logiciel ne peut pas etre vide"};
    }
}

void Logiciel::definirVersion(std::string version)
{
    if (version.empty()) {
        throw ErreurValidation{"La version du logiciel ne peut pas etre vide"};
    }
    version_ = std::move(version);
}

bool correspondLogiciel(const Logiciel& logiciel, std::string_view nomRequis,
                        std::string_view versionMinimale)
{
    if (!logiciel.licenceValide() || logiciel.nom() != nomRequis) {
        return false;
    }
    if (versionMinimale.empty()) {
        return true;
    }
    return logiciel.version() >= versionMinimale;
}

} // namespace labo
