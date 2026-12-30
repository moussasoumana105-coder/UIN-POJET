#pragma once
#include <filesystem>
#include <ostream>

#include "uincampus/laboratoires/parc.hpp"

namespace uin::laboratoires {

/// Rapport 1 (EF-C09) : laboratoires, postes, états et logiciels.
void afficher_inventaire(std::ostream& sortie, const Parc& parc);

/// Rapport 2 : incidents par état et par poste.
void afficher_statistiques_incidents(std::ostream& sortie, const Parc& parc);

/// Export CSV de l'inventaire, lisible dans un tableur en français (BOM UTF-8, séparateur « ; »).
/// @throws ErreurStockage si le fichier ne peut pas être écrit
void exporter_inventaire_csv(const Parc& parc, const std::filesystem::path& chemin);

}
