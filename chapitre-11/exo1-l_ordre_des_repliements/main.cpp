#include <iostream>
#include <string>

int main() {
    int nombreMachines = 0;
    if (!(std::cin >> nombreMachines) || nombreMachines < 0) {
        return 0;
    }

    int nombreCasques = 0;
    int nombreReplis = 0;
    int nombreRefus = 0;

    for (int i = 0; i < nombreMachines; ++i) {
        std::string nom;
        int env = 0;
        int loader = 0;
        int direct = 0;
        int simulateur = 0;
        if (!(std::cin >> nom >> env >> loader >> direct >> simulateur)) {
            return 0;
        }

        const char* chemin = "AUCUN";
        if (env == 1) {
            chemin = "ENV";
            ++nombreCasques;
        } else if (loader == 1) {
            chemin = "LOADER";
            ++nombreCasques;
        } else if (direct == 1) {
            chemin = "DIRECT";
            ++nombreCasques;
        } else if (simulateur == 1) {
            chemin = "SIM";
            ++nombreReplis;
        } else {
            ++nombreRefus;
        }

        std::cout << nom << ' ' << chemin << '\n';
    }

    std::cout << "CASQUES " << nombreCasques << '\n';
    std::cout << "REPLIS " << nombreReplis << '\n';
    std::cout << "REFUS " << nombreRefus << '\n';
    return 0;
}
