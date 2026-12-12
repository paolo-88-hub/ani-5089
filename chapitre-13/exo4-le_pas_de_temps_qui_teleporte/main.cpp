#include <iostream>

int main() {
    long long vitesse;
    long long pasDefaut;
    if (!(std::cin >> vitesse >> pasDefaut)) {
        return 0;
    }

    int nombreTours;
    std::cin >> nombreTours;

    long long bornes = 0;
    long long distanceTotale = 0;

    for (int i = 0; i < nombreTours; ++i) {
        long long pas;
        std::cin >> pas;

        bool borne = false;
        if (pas < 0 || pas > 250000) {
            pas = pasDefaut;
            borne = true;
            ++bornes;
        }

        const long long distance = vitesse * pas / 1000000;
        distanceTotale += distance;

        std::cout << pas << ' ' << distance << ' '
                  << (borne ? "BORNE" : "OK") << '\n';
    }

    std::cout << "BORNES " << bornes << '\n';
    std::cout << "TOTAL " << distanceTotale << '\n';
    return 0;
}
