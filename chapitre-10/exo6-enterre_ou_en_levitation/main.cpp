#include <iostream>
#include <string>

int main() {
    int hauteurYeux = 0;
    int nombreCas = 0;
    if (!(std::cin >> hauteurYeux >> nombreCas) || nombreCas < 0) {
        return 0;
    }

    int nombreDecalees = 0;

    for (int i = 0; i < nombreCas; ++i) {
        std::string nom;
        std::string espacePose;
        std::string espaceCouche;
        if (!(std::cin >> nom >> espacePose >> espaceCouche)) {
            return 0;
        }

        int decalage = 0;
        const char* verdict = "OK";

        if (espacePose == "STAGE" && espaceCouche == "LOCAL") {
            decalage = hauteurYeux;
            verdict = "LEVITATION";
        } else if (espacePose == "LOCAL" && espaceCouche == "STAGE") {
            decalage = -hauteurYeux;
            verdict = "ENTERRE";
        }

        if (verdict != std::string("OK")) {
            ++nombreDecalees;
        }

        std::cout << nom << ' ' << decalage << ' ' << verdict << '\n';
    }

    std::cout << "DECALEES " << nombreDecalees << '\n';
    return 0;
}
