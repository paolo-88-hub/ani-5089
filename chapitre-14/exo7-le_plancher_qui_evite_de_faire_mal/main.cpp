#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t distanceMinimale = 0;
    int nombreSources = 0;
    if (!(std::cin >> distanceMinimale >> nombreSources)) {
        return 0;
    }

    int planchers = 0;
    int dangereuses = 0;

    for (int i = 0; i < nombreSources; ++i) {
        std::string nom;
        std::int64_t distance = 0;
        std::cin >> nom >> distance;

        const std::int64_t distanceRetenue =
            (distance > distanceMinimale) ? distance : distanceMinimale;
        const std::int64_t gainAvecPlancher =
            distanceMinimale * 1000 / distanceRetenue;

        const bool estDangereuse =
            (distance == 0) || (distanceMinimale * 1000 / distance >= 10000);
        if (estDangereuse) {
            ++dangereuses;
        }

        const bool estPlafonnee = distance < distanceMinimale;
        if (estPlafonnee) {
            ++planchers;
        }

        std::cout << nom << ' ' << gainAvecPlancher << ' ';
        if (distance == 0) {
            std::cout << "INFINI";
        } else {
            std::cout << distanceMinimale * 1000 / distance;
        }
        std::cout << ' ' << (estPlafonnee ? "PLANCHER" : "OK") << '\n';
    }

    std::cout << "PLANCHERS " << planchers << '\n';
    std::cout << "DANGEREUX " << dangereuses << '\n';
    return 0;
}
