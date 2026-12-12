#include <iomanip>
#include <iostream>

#include "manche.h"

int main() {
    constexpr double zoneMorte = 0.15;
    constexpr double vitesseMaximale = 2.5;
    constexpr double valeursManche[] = {0.0, 0.08, 0.15, 0.30, 0.60, 1.00};

    std::cout << std::fixed << std::setprecision(3);
    for (const double axe : valeursManche) {
        const double vitesseSeuil =
            vitesseSeuillee(axe, zoneMorte, vitesseMaximale);
        const double vitesseRetiree =
            vitesseAvecZoneRetiree(axe, zoneMorte, vitesseMaximale);
        std::cout << std::setprecision(2) << axe << ' '
                  << std::setprecision(3) << vitesseSeuil << ' '
                  << vitesseRetiree << '\n';
    }

    return 0;
}
