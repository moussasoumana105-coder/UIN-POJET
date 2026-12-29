#pragma once
#include "uinlabo/laboratoire.hpp"
#include <filesystem>

namespace labo {

void sauvegarderLaboratoireJson(const Laboratoire& lab, const std::filesystem::path& chemin);
Laboratoire chargerLaboratoireJson(const std::filesystem::path& chemin);

} // namespace labo
