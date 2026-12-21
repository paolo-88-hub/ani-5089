#include <cstdlib>
#include <iostream>
#include <string>

int main() {
    int nombreSources = 0;
    if (!(std::cin >> nombreSources)) {
        return 0;
    }

    int partiels = 0;
    int sauts = 0;

    for (int i = 0; i < nombreSources; ++i) {
        std::string nom;
        int centre = 0;
        int haut = 0;
        int cote = 0;
        int volume = 0;
        std::cin >> nom >> centre >> haut >> cote >> volume;

        const int bloques = centre + haut + cote;
        const int occlusionTroisRayons = bloques * 1000 / 3;
        const int volumeResultant = volume * (1000 - occlusionTroisRayons) / 1000;
        const int occlusionUnRayon = (centre == 1) ? 1000 : 0;

        std::string verdict;
        if (bloques == 0) {
            verdict = "LIBRE";
        } else if (bloques == 3) {
            verdict = "OCCLUS";
        } else {
            verdict = "PARTIEL";
            ++partiels;
        }

        if (std::abs(occlusionTroisRayons - occlusionUnRayon) > 333) {
            ++sauts;
        }

        std::cout << nom << ' ' << occlusionTroisRayons << ' ' << volumeResultant
                  << ' ' << occlusionUnRayon << ' ' << verdict << '\n';
    }

    std::cout << "PARTIELS " << partiels << '\n';
    std::cout << "SAUTS " << sauts << '\n';
    return 0;
}
