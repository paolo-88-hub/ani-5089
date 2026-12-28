#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    std::string hote;
    int nombreActions;
    if (!(std::cin >> hote >> nombreActions)) {
        return 0;
    }

    std::unordered_map<std::string, std::string> proprietaires;
    int refus = 0;

    for (int numero = 1; numero <= nombreActions; ++numero) {
        std::string acteur;
        std::string action;
        std::string objet;
        std::cin >> acteur >> action >> objet;

        auto proprietaire = proprietaires.find(objet);
        if (proprietaire == proprietaires.end()) {
            proprietaire = proprietaires.emplace(objet, hote).first;
        }

        std::string verdict;
        if (action == "SAISIR") {
            if (proprietaire->second == hote) {
                proprietaire->second = acteur;
                verdict = "ACCORDE";
            } else if (proprietaire->second == acteur) {
                verdict = "DEJA A VOUS";
                ++refus;
            } else {
                verdict = "TENU PAR " + proprietaire->second;
                ++refus;
            }
        } else if (proprietaire->second == acteur) {
            proprietaire->second = hote;
            verdict = "RENDU";
        } else {
            verdict = "PAS A VOUS";
            ++refus;
        }

        std::cout << numero << ' ' << acteur << ' ' << action << ' ' << objet << ' ' << verdict << '\n';
    }

    int libres = 0;
    for (const auto& entree : proprietaires) {
        if (entree.second == hote) {
            ++libres;
        }
    }

    std::cout << "REFUS " << refus << '\n';
    std::cout << "LIBRES " << libres << '\n';
    return 0;
}
