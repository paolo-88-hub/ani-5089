#include <iostream>
#include <string>

int main() {
    int nombreTrames = 0;
    if (!(std::cin >> nombreTrames) || nombreTrames < 0) {
        return 0;
    }

    int nombreRefusees = 0;
    int nombreAverties = 0;

    for (int i = 0; i < nombreTrames; ++i) {
        std::string nom;
        int commencee = 0;
        int renduDemande = 0;
        int chaineGauche = 0;
        int chaineDroite = 0;
        if (!(std::cin >> nom >> commencee >> renduDemande >> chaineGauche >>
              chaineDroite)) {
            return 0;
        }

        std::string verdict;
        if (commencee == 0) {
            verdict = "REFUSEE";
            ++nombreRefusees;
        } else if (renduDemande == 0) {
            if (chaineGauche == 0 && chaineDroite == 0) {
                verdict = "OK";
            } else {
                verdict = "COUCHE SANS RENDU";
            }
        } else if (chaineGauche == 1 && chaineDroite == 1) {
            verdict = "OK";
        } else if (chaineGauche == 0 && chaineDroite == 0) {
            verdict = "SOUMISSION VIDE";
        } else if (chaineGauche == 0) {
            verdict = "OEIL NOIR G";
        } else {
            verdict = "OEIL NOIR D";
        }

        if (verdict != "OK" && verdict != "REFUSEE") {
            ++nombreAverties;
        }

        std::cout << nom << ' ' << verdict << '\n';
    }

    std::cout << "REFUSEES " << nombreRefusees << '\n';
    std::cout << "AVERTIES " << nombreAverties << '\n';
    return 0;
}
