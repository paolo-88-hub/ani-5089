#include <iostream>
#include <string>

long long pixelsParOeil(long long largeur, long long hauteur, int echelle) {
    const long long largeurRendue = largeur * echelle / 1000;
    const long long hauteurRendue = hauteur * echelle / 1000;
    return largeurRendue * hauteurRendue;
}

long long tempsGpu(long long fixe, long long pente, long long pixels) {
    return fixe + pente * pixels / 1000000;
}

int main() {
    long long fixe;
    long long pente;
    long long budget;
    int nombreCas;

    if (!(std::cin >> fixe >> pente >> budget >> nombreCas)) {
        return 0;
    }

    int tiennent = 0;

    for (int i = 0; i < nombreCas; ++i) {
        std::string nom;
        long long largeur;
        long long hauteur;
        int echelle;
        std::cin >> nom >> largeur >> hauteur >> echelle;

        const long long pixels = pixelsParOeil(largeur, hauteur, echelle);
        const long long temps = tempsGpu(fixe, pente, pixels);
        const bool tient = temps <= budget;

        if (tient) {
            ++tiennent;
        }

        int meilleureEchelle = -1;
        for (int candidate = 200; candidate <= 2000; candidate += 5) {
            const long long pixelsCandidate = pixelsParOeil(largeur, hauteur, candidate);
            const long long tempsCandidate = tempsGpu(fixe, pente, pixelsCandidate);
            if (tempsCandidate <= budget) {
                meilleureEchelle = candidate;
            }
        }

        std::cout << nom << ' ' << pixels << ' ' << temps << ' '
                  << (tient ? "TIENT" : "DEPASSE") << ' ';
        if (meilleureEchelle == -1) {
            std::cout << "AUCUNE";
        } else {
            std::cout << meilleureEchelle;
        }
        std::cout << '\n';
    }

    std::cout << "TIENNENT " << tiennent << '\n';
    return 0;
}
