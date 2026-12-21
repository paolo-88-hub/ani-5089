#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t facteur = 0;
    std::int64_t reference = 0;
    if (!(std::cin >> facteur >> reference)) {
        return 0;
    }

    int nombreBoutons = 0;
    if (!(std::cin >> nombreBoutons)) {
        return 0;
    }

    const std::int64_t angleMinimal = facteur * reference;
    int tropPetites = 0;

    for (int i = 0; i < nombreBoutons; ++i) {
        std::string nom;
        std::int64_t largeur = 0;
        std::int64_t distance = 0;
        std::cin >> nom >> largeur >> distance;

        std::int64_t angle = 0;
        std::int64_t largeurMinimale = 0;
        if (distance != 0) {
            angle = largeur * 5700 / distance;
            largeurMinimale = angleMinimal * distance / 5700;
        }

        std::string verdict;
        if (angle >= angleMinimal) {
            verdict = "ASSEZ GRANDE";
        } else {
            verdict = "TROP PETITE";
            ++tropPetites;
        }

        std::cout << nom << ' ' << angle << ' ' << largeurMinimale << ' '
                  << verdict << '\n';
    }

    std::cout << "TROP PETITES " << tropPetites << '\n';
    std::cout << "MINIMUM ANGLE " << angleMinimal << '\n';
    return 0;
}
