#include <iostream>
#include <string>

enum class EtatTrame {
    Repos,
    Attendue,
    Commencee
};

int main() {
    int nombreGestes = 0;
    if (!(std::cin >> nombreGestes) || nombreGestes < 0) {
        return 0;
    }

    EtatTrame etat = EtatTrame::Repos;
    int nombreFautes = 0;
    int premierBlocage = 0;

    for (int numero = 1; numero <= nombreGestes; ++numero) {
        std::string geste;
        if (!(std::cin >> geste)) {
            return 0;
        }

        std::string verdict = "OK";

        if (geste == "ATTEND") {
            if (etat == EtatTrame::Repos) {
                etat = EtatTrame::Attendue;
            } else if (etat == EtatTrame::Attendue) {
                verdict = "DEJA ATTENDUE";
            } else {
                verdict = "TRAME EN COURS";
                if (premierBlocage == 0) {
                    premierBlocage = numero;
                }
            }
        } else if (geste == "COMMENCE") {
            if (etat == EtatTrame::Attendue) {
                etat = EtatTrame::Commencee;
            } else if (etat == EtatTrame::Repos) {
                verdict = "PAS ATTENDUE";
            } else {
                verdict = "DEJA COMMENCEE";
            }
        } else if (geste == "FINIT") {
            if (etat == EtatTrame::Commencee) {
                etat = EtatTrame::Repos;
            } else {
                verdict = "PAS COMMENCEE";
            }
        } else {
            verdict = "GESTE INCONNU";
        }

        if (verdict != "OK") {
            ++nombreFautes;
        }

        std::cout << numero << ' ' << geste << ' ' << verdict << '\n';
    }

    std::cout << "FAUTES " << nombreFautes << '\n';
    std::cout << "BLOQUE " << premierBlocage << '\n';
    return 0;
}
