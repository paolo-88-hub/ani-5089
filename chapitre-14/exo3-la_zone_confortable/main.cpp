#include <iostream>
#include <string>

int main() {
    int nombrePanneaux = 0;
    if (!(std::cin >> nombrePanneaux)) {
        return 0;
    }

    int confortables = 0;
    int tropPres = 0;

    for (int i = 0; i < nombrePanneaux; ++i) {
        std::string nom;
        int distance = 0;
        int caracteres = 0;
        std::cin >> nom >> distance >> caracteres;

        std::string verdict;
        if (distance < 750) {
            verdict = "TROP PRES";
            ++tropPres;
        } else if (distance > 3000) {
            verdict = "TROP LOIN";
        } else if (caracteres > 100) {
            verdict = "TROP DENSE";
        } else {
            verdict = "OK";
            ++confortables;
        }

        std::cout << nom << ' ' << verdict << '\n';
    }

    std::cout << "CONFORTABLES " << confortables << '\n';
    std::cout << "TROP PRES " << tropPres << '\n';
    return 0;
}
