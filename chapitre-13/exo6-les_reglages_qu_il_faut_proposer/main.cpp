#include <iostream>
#include <string>

int main() {
    int nombreApplications;
    if (!(std::cin >> nombreApplications)) {
        return 0;
    }

    int accessibles = 0;

    for (int i = 0; i < nombreApplications; ++i) {
        std::string nom;
        std::string deplacement;
        std::string rotation;
        int vignettage;
        int reglagesAvant;
        std::cin >> nom >> deplacement >> rotation
                 >> vignettage >> reglagesAvant;

        std::string verdict;
        if (deplacement == "CONTINU") {
            verdict = "PAS DE TELEPORTATION";
        } else if (rotation == "CONTINUE") {
            verdict = "PAS DE CRANS";
        } else if (deplacement != "LES_DEUX" || rotation != "LES_DEUX") {
            verdict = "PAS DE CHOIX";
        } else if (vignettage == 0) {
            verdict = "PAS DE VIGNETTAGE";
        } else if (reglagesAvant == 0) {
            verdict = "REGLAGES CACHES";
        } else {
            verdict = "ACCESSIBLE";
            ++accessibles;
        }

        std::cout << nom << ' ' << verdict << '\n';
    }

    std::cout << "ACCESSIBLES " << accessibles << '\n';
    return 0;
}
