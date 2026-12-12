#include <cmath>
#include <iostream>
#include <string>

long long racineEntiere(long long valeur) {
    if (valeur == 0) {
        return 0;
    }

    long long racine = static_cast<long long>(
        std::sqrt(static_cast<long double>(valeur)));

    while ((racine + 1) <= valeur / (racine + 1)) {
        ++racine;
    }
    while (racine > valeur / racine) {
        --racine;
    }

    return racine;
}

int main() {
    int nombreRegards;
    if (!(std::cin >> nombreRegards)) {
        return 0;
    }

    int verticaux = 0;
    int utilisables = 0;

    for (int i = 0; i < nombreRegards; ++i) {
        std::string nom;
        long long x;
        long long y;
        long long z;
        std::cin >> nom >> x >> y >> z;

        const long long longueur = racineEntiere(x * x + z * z);
        if (longueur <= 100) {
            ++verticaux;
            std::cout << nom << " REGARD VERTICAL\n";
            continue;
        }

        ++utilisables;
        const long long avantX = x * 1000 / longueur;
        const long long avantZ = z * 1000 / longueur;
        const long long droiteX = -avantZ;
        const long long droiteZ = avantX;

        std::cout << nom << ' ' << avantX << ' ' << avantZ << ' '
                  << droiteX << ' ' << droiteZ << '\n';
    }

    std::cout << "VERTICAUX " << verticaux << '\n';
    std::cout << "UTILISABLES " << utilisables << '\n';
    return 0;
}
