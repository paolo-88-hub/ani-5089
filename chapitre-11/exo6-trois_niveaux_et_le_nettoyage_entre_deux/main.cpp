#include <iostream>
#include <string>

int main() {
    int nombreMachines = 0;
    if (!(std::cin >> nombreMachines) || nombreMachines < 0) {
        return 0;
    }

    int nombreCasques = 0;
    int nombreHybrides = 0;

    for (int i = 0; i < nombreMachines; ++i) {
        std::string nom;
        int casqueDisponible = 0;
        int carteDisponible = 0;
        int logicielDisponible = 0;
        int nettoyageEffectue = 0;
        if (!(std::cin >> nom >> casqueDisponible >> carteDisponible >>
              logicielDisponible >> nettoyageEffectue)) {
            return 0;
        }

        const char* niveauRetenu = "AUCUN";
        int descentes = 0;

        if (casqueDisponible == 1) {
            niveauRetenu = "CASQUE";
        } else {
            ++descentes;
            if (carteDisponible == 1) {
                niveauRetenu = "CARTE";
            } else {
                ++descentes;
                if (logicielDisponible == 1) {
                    niveauRetenu = "LOGICIEL";
                } else {
                    ++descentes;
                }
            }
        }

        const bool hybride = descentes > 0 && nettoyageEffectue == 0;
        if (niveauRetenu == std::string("CASQUE")) {
            ++nombreCasques;
        }
        if (hybride) {
            ++nombreHybrides;
        }

        std::cout << nom << ' ' << niveauRetenu << ' ' << descentes << ' '
                  << (hybride ? "HYBRIDE" : "PROPRE") << '\n';
    }

    std::cout << "CASQUES " << nombreCasques << '\n';
    std::cout << "HYBRIDES " << nombreHybrides << '\n';
    return 0;
}
