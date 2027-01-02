#include <iostream>
#include <string>

int main() {
    long long facteur = 0;
    int nombrePaquets = 0;
    if (!(std::cin >> facteur >> nombrePaquets)) {
        return 0;
    }

    int sains = 0;
    long long total = 0;

    for (int i = 0; i < nombrePaquets; ++i) {
        std::string nom;
        long long tailleExecutable = 0;
        std::string configuration;
        long long texturesOriginales = 0;
        long long texturesEmployees = 0;
        int livreOrigines = 0;
        long long autres = 0;
        std::cin >> nom >> tailleExecutable >> configuration
                 >> texturesOriginales >> texturesEmployees >> livreOrigines >> autres;

        long long executableLivre = tailleExecutable;
        if (configuration == "Debug") {
            executableLivre = tailleExecutable * facteur / 100;
        }

        const long long texturesLivrees =
            livreOrigines != 0 ? texturesOriginales : texturesEmployees;
        const long long tailleLivree = executableLivre + texturesLivrees + autres;
        const long long tailleAttendue = tailleExecutable + texturesEmployees + autres;
        const long long rapport =
            tailleAttendue == 0 ? 0 : tailleLivree * 100 / tailleAttendue;

        std::string verdict;
        if (rapport <= 120) {
            verdict = "SAIN";
            ++sains;
        } else if (rapport <= 500) {
            verdict = "GROS";
        } else {
            verdict = "DIX FOIS";
        }

        total += tailleLivree;
        std::cout << nom << ' ' << tailleLivree << ' ' << tailleAttendue << ' '
                  << rapport << ' ' << verdict << '\n';
    }

    std::cout << "SAINS " << sains << '\n';
    std::cout << "TOTAL " << total << '\n';
    return 0;
}
