#include <iostream>
#include <stack>
#include <string>

struct Etat {
    long long position;
    bool present;
};

struct Commande {
    Etat avant;
    Etat apres;
};

int main() {
    int nombreActions = 0;
    if (!(std::cin >> nombreActions)) {
        return 0;
    }

    Etat objet{0, false};
    std::stack<Commande> faites;
    std::stack<Commande> defaites;
    int refus = 0;

    for (int numero = 1; numero <= nombreActions; ++numero) {
        std::string action;
        std::cin >> action;

        bool refusee = false;
        std::string raison;

        if (action == "POSER") {
            long long position = 0;
            std::cin >> position;
            Commande commande{objet, {position, true}};
            objet = commande.apres;
            faites.push(commande);
            defaites = std::stack<Commande>{};
        } else if (action == "DEPLACER") {
            long long position = 0;
            std::cin >> position;
            if (!objet.present) {
                refusee = true;
                raison = "ABSENT";
            } else {
                Commande commande{objet, {position, true}};
                objet = commande.apres;
                faites.push(commande);
                defaites = std::stack<Commande>{};
            }
        } else if (action == "ANNULER") {
            if (faites.empty()) {
                refusee = true;
                raison = "RIEN AVANT";
            } else {
                Commande commande = faites.top();
                faites.pop();
                objet = commande.avant;
                defaites.push(commande);
            }
        } else if (action == "REFAIRE") {
            if (defaites.empty()) {
                refusee = true;
                raison = "RIEN APRES";
            } else {
                Commande commande = defaites.top();
                defaites.pop();
                objet = commande.apres;
                faites.push(commande);
            }
        }

        if (refusee) {
            ++refus;
            std::cout << numero << ' ' << action << " REFUSE " << raison << '\n';
        } else {
            std::cout << numero << ' ' << action << ' ' << objet.position << ' '
                      << (objet.present ? 1 : 0) << ' ' << faites.size() << '\n';
        }
    }

    std::cout << "REFUS " << refus << '\n';
    std::cout << "HISTORIQUE " << faites.size() << '\n';
    return 0;
}
