#include <iostream>
#include <string>

int main() {
    long long tolerance = 0;
    int nombreMesures = 0;
    if (!(std::cin >> tolerance >> nombreMesures) || nombreMesures < 0) {
        return 0;
    }

    int nombreDivergents = 0;

    for (int i = 0; i < nombreMesures; ++i) {
        std::string nom;
        long long valeurSimulateur = 0;
        long long valeurCasque = 0;
        if (!(std::cin >> nom >> valeurSimulateur >> valeurCasque)) {
            return 0;
        }

        const unsigned long long ecart = valeurSimulateur >= valeurCasque
            ? static_cast<unsigned long long>(valeurSimulateur) -
                  static_cast<unsigned long long>(valeurCasque)
            : static_cast<unsigned long long>(valeurCasque) -
                  static_cast<unsigned long long>(valeurSimulateur);

        const char* verdict = "IDENTIQUE";
        if (ecart == 0) {
            verdict = "IDENTIQUE";
        } else if (ecart <= static_cast<unsigned long long>(tolerance)) {
            verdict = "TOLERE";
        } else {
            verdict = "DIVERGE";
            ++nombreDivergents;
        }

        std::cout << nom << ' ' << ecart << ' ' << verdict << '\n';
    }

    const int prouve = nombreMesures > 0 && nombreDivergents == 0 ? 1 : 0;
    std::cout << "DIVERGENTS " << nombreDivergents << '\n';
    std::cout << "PROUVE " << prouve << '\n';
    return 0;
}
