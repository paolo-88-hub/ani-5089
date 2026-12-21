#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t densite = 0;
    int nombreTextes = 0;

    if (!(std::cin >> densite >> nombreTextes)) {
        return 0;
    }

    int lisibles = 0;
    int illisibles = 0;

    for (int i = 0; i < nombreTextes; ++i) {
        std::string nom;
        std::int64_t hauteur = 0;
        std::int64_t distance = 0;
        std::cin >> nom >> hauteur >> distance;

        std::int64_t angle = 0;
        std::int64_t pixels = 0;
        std::int64_t hauteurMinimale = 0;

        if (distance != 0) {
            angle = hauteur * 5700 / distance;
            pixels = densite * angle / 100;
            hauteurMinimale = distance / 57;
        }

        std::string verdict;
        if (pixels < 10) {
            verdict = "ILLISIBLE";
            ++illisibles;
        } else if (pixels < 20) {
            verdict = "PENIBLE";
        } else {
            verdict = "LISIBLE";
            ++lisibles;
        }

        std::cout << nom << ' ' << angle << ' ' << pixels << ' '
                  << hauteurMinimale << ' ' << verdict << '\n';
    }

    std::cout << "LISIBLES " << lisibles << '\n';
    std::cout << "ILLISIBLES " << illisibles << '\n';
    return 0;
}
