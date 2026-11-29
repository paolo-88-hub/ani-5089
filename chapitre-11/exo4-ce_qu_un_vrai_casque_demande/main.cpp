#include <iostream>
#include <string>

int main() {
    long long echelle = 0;
    long long budget = 0;
    if (!(std::cin >> echelle >> budget) || echelle < 0 || budget < 0) {
        return 0;
    }

    int nombreCasques = 0;
    if (!(std::cin >> nombreCasques) || nombreCasques < 0) {
        return 0;
    }

    int nombreQuiTiennent = 0;
    long long totalEconomise = 0;

    for (int i = 0; i < nombreCasques; ++i) {
        std::string nom;
        long long largeurRecommandee = 0;
        long long hauteurRecommandee = 0;
        if (!(std::cin >> nom >> largeurRecommandee >> hauteurRecommandee)) {
            return 0;
        }

        const long long largeurRendue = largeurRecommandee * echelle / 1000;
        const long long hauteurRendue = hauteurRecommandee * echelle / 1000;
        const long long pixelsRendus = largeurRendue * hauteurRendue * 2;
        const long long pixelsAucuneEchelle =
            largeurRecommandee * hauteurRecommandee * 2;
        totalEconomise += pixelsAucuneEchelle - pixelsRendus;

        const bool tient = pixelsRendus <= budget;
        if (tient) {
            ++nombreQuiTiennent;
        }

        std::cout << nom << ' ' << largeurRendue << ' ' << hauteurRendue << ' '
                  << pixelsRendus << ' ' << (tient ? "TIENT" : "DEPASSE")
                  << '\n';
    }

    std::cout << "TIENNENT " << nombreQuiTiennent << '\n';
    std::cout << "ECONOMISES " << totalEconomise << '\n';
    return 0;
}
