#include <iostream>
#include <string>

struct ReglagesProposes {
    std::string deplacement = "teleportation par defaut (continu disponible)";
    std::string rotation = "par crans par defaut (continue disponible)";
    int angleDesCransDegres = 15;
    bool vignettage = true;
};

int main() {
    const ReglagesProposes reglages;

    std::cout << "Reglages proposes avant le premier essai\n";
    std::cout << "Deplacement : " << reglages.deplacement << '\n';
    std::cout << "Rotation : " << reglages.rotation << '\n';
    std::cout << "Angle des crans : " << reglages.angleDesCransDegres
              << " degres (modifiable)\n";
    std::cout << "Vignettage : "
              << (reglages.vignettage ? "active et reglable" : "desactive")
              << '\n';

    return 0;
}