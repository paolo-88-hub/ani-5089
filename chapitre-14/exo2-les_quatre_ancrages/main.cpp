#include <iostream>
#include <string>

int main() {
    int nombreInformations = 0;
    if (!(std::cin >> nombreInformations)) {
        return 0;
    }

    int seDerobent = 0;
    int bienPlacees = 0;

    for (int i = 0; i < nombreInformations; ++i) {
        std::string nom;
        std::string nature;
        std::string ancrage;
        std::cin >> nom >> nature >> ancrage;

        std::string recommande;
        if (nature == "LIEU") {
            recommande = "MONDE";
        } else if (nature == "EMPORTE") {
            recommande = "CORPS";
        } else if (nature == "CONSULTE") {
            recommande = "MAIN";
        } else if (nature == "ALERTE_BREVE") {
            recommande = "TETE";
        } else {
            recommande = "INCONNU";
        }

        std::string verdict;
        if (recommande == "INCONNU") {
            verdict = "INCONNU";
        } else if (ancrage == recommande) {
            verdict = "OK";
            ++bienPlacees;
        } else if (ancrage == "TETE") {
            verdict = "SE DEROBE";
            ++seDerobent;
        } else {
            verdict = "MAUVAIS ANCRAGE";
        }

        std::cout << nom << ' ' << recommande << ' ' << verdict << '\n';
    }

    std::cout << "SE DEROBENT " << seDerobent << '\n';
    std::cout << "BIEN PLACEES " << bienPlacees << '\n';
    return 0;
}
