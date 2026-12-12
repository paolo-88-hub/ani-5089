#include <cstdlib>
#include <iostream>

int main() {
    long long cran;
    long long seuil;
    if (!(std::cin >> cran >> seuil)) {
        return 0;
    }

    int nombreImages;
    std::cin >> nombreImages;

    bool arme = true;
    long long angleCumule = 0;
    int cransDonnes = 0;
    int sansArmement = 0;

    for (int image = 1; image <= nombreImages; ++image) {
        long long axe;
        std::cin >> axe;

        const long long valeurAbsolue = std::llabs(axe);
        long long pivot = 0;

        if (valeurAbsolue < seuil) {
            arme = true;
        } else {
            ++sansArmement;
            if (arme) {
                pivot = axe < 0 ? -cran : cran;
                arme = false;
                ++cransDonnes;
            }
        }

        angleCumule += pivot;
        std::cout << image << ' ' << axe << ' ' << pivot << ' '
                  << angleCumule << '\n';
    }

    std::cout << "CRANS " << cransDonnes << '\n';
    std::cout << "SANS ARMEMENT " << sansArmement << '\n';
    return 0;
}
