#include <array>
#include <string_view>

namespace panneau_vr {

constexpr std::string_view texte =
    "Bienvenue dans la salle.\n"
    "Prenez le temps d'observer.";

constexpr int distanceReferenceMm = 1500;
constexpr int hauteurLettreMm = distanceReferenceMm / 57;
constexpr int densitePixelsParDegre = 21;
constexpr int seuilLisiblePixels = 20;
constexpr int largeurPanneauMm = 720;
constexpr int hauteurPanneauMm = 320;
constexpr std::array<int, 3> distancesMm = {750, 1500, 3000};

constexpr int angleCentiemes(int distanceMm) {
    return hauteurLettreMm * 5700 / distanceMm;
}

constexpr int pixelsLettre(int distanceMm) {
    return densitePixelsParDegre * angleCentiemes(distanceMm) / 100;
}

static_assert(texte.size() <= 100, "Le panneau doit rester sous 100 caracteres.");
static_assert(hauteurLettreMm == 26, "La hauteur est calculee avec distance / 57.");
static_assert(pixelsLettre(750) == 41);
static_assert(pixelsLettre(1500) == 20);
static_assert(pixelsLettre(3000) == 10);
static_assert(pixelsLettre(1500) >= seuilLisiblePixels);
static_assert(pixelsLettre(3000) < seuilLisiblePixels);

struct ConfigurationPanneau {
    std::string_view texteAffiche;
    int hauteurLettreMm;
    int largeurMm;
    int hauteurMm;
    int distanceMm;
    bool ancreAuMonde;
};

constexpr ConfigurationPanneau configurer(int distanceMm) {
    return {texte, hauteurLettreMm, largeurPanneauMm, hauteurPanneauMm, distanceMm, true};
}

constexpr std::array<ConfigurationPanneau, 3> panneaux = {
    configurer(distancesMm[0]),
    configurer(distancesMm[1]),
    configurer(distancesMm[2])
};

static_assert(panneaux[0].distanceMm == 750 &&
              panneaux[1].distanceMm == 1500 &&
              panneaux[2].distanceMm == 3000,
              "Les trois configurations doivent correspondre aux distances demandees.");

} // namespace panneau_vr

int main() {
    return 0;
}
