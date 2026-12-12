#ifndef MANCHE_H
#define MANCHE_H

#include <cmath>

inline double vitesseSeuillee(double axe, double zoneMorte,
                              double vitesseMaximale) {
    if (std::abs(axe) < zoneMorte) {
        return 0.0;
    }

    const double signe = axe < 0.0 ? -1.0 : 1.0;
    return signe * vitesseMaximale * std::abs(axe);
}

inline double vitesseAvecZoneRetiree(double axe, double zoneMorte,
                                     double vitesseMaximale) {
    const double valeurAbsolue = std::abs(axe);
    if (valeurAbsolue < zoneMorte) {
        return 0.0;
    }

    const double signe = axe < 0.0 ? -1.0 : 1.0;
    if (zoneMorte >= 1.0) {
        return signe * vitesseMaximale;
    }

    const double valeurNormalisee =
        (valeurAbsolue - zoneMorte) / (1.0 - zoneMorte);
    return signe * vitesseMaximale * valeurNormalisee;
}

#endif
