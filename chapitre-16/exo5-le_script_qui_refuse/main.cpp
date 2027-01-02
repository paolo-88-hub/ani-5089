#include <iostream>
#include <string>

int main() {
    int nombreLivraisons = 0;
    if (!(std::cin >> nombreLivraisons)) {
        return 0;
    }

    int arrets = 0;
    int passes = 0;

    for (int i = 0; i < nombreLivraisons; ++i) {
        std::string nom;
        std::string configuration;
        int cleDonnee = 0;
        int cleDansDepot = 0;
        int journal = 0;
        int appareils = 0;
        std::cin >> nom >> configuration >> cleDonnee >> cleDansDepot >> journal >> appareils;

        std::string verdict;
        bool bloque = false;

        if (configuration != "Release") {
            verdict = "ARRET CONFIGURATION";
            bloque = true;
        } else if (cleDonnee == 0) {
            verdict = "ARRET SANS CLE";
            bloque = true;
        } else if (cleDansDepot != 0) {
            verdict = "ARRET CLE DANS LE DEPOT";
            bloque = true;
        } else if (appareils == 0) {
            verdict = "ARRET AUCUN APPAREIL";
            bloque = true;
        } else if (appareils > 1) {
            verdict = "ARRET PLUSIEURS APPAREILS";
            bloque = true;
        } else if (journal == 0) {
            verdict = "PASSE AVEC RAPPEL";
        } else {
            verdict = "PASSE";
        }

        if (bloque) {
            ++arrets;
        } else {
            ++passes;
        }
        std::cout << nom << ' ' << verdict << '\n';
    }

    std::cout << "ARRETS " << arrets << '\n';
    std::cout << "PASSES " << passes << '\n';
    return 0;
}
