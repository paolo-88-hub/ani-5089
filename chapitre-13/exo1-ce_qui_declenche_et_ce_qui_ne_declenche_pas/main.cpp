#include <iostream>
#include <string>

struct Mouvement {
    const char* niveau;
    int poids;
};

Mouvement classerMouvement(const std::string& nom) {
    if (nom == "TOURNER_LA_TETE" || nom == "MARCHER") {
        return {"NUL", 0};
    }
    if (nom == "VITESSE_CONSTANTE") {
        return {"FAIBLE", 1};
    }
    if (nom == "ACCELERER" || nom == "MONTER_DESCENDRE") {
        return {"FORT", 3};
    }
    if (nom == "TOURNER_A_LA_MANETTE" ||
        nom == "DEPLACE_SANS_LE_VOULOIR") {
        return {"TRES_FORT", 8};
    }
    return {"INCONNU", 0};
}

int main() {
    int nombreMouvements;
    if (!(std::cin >> nombreMouvements)) {
        return 0;
    }

    long long total = 0;
    int tresForts = 0;

    for (int i = 0; i < nombreMouvements; ++i) {
        std::string nom;
        long long secondes;
        std::cin >> nom >> secondes;

        const Mouvement mouvement = classerMouvement(nom);
        const long long score = secondes * mouvement.poids;
        total += score;

        if (std::string(mouvement.niveau) == "TRES_FORT") {
            ++tresForts;
        }

        std::cout << nom << ' ' << mouvement.niveau << ' ' << score << '\n';
    }

    std::cout << "TOTAL " << total << '\n';
    std::cout << "TRES FORTS " << tresForts << '\n';
    return 0;
}
