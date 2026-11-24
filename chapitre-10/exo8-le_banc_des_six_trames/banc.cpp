#include "couches.h"

#include <iostream>

void finirTrame(int& tramesTerminees) {
    ++tramesTerminees;
}

int main() {
    constexpr int nombreImages = 3;
    constexpr int nombreTrames = 6;

    int indexImage = 0;
    int angleTeteDegres = 0;
    int tramesTerminees = 0;

    std::cout << "image on rend couches soumises index d'image\n";

    for (int numeroTrame = 1; numeroTrame <= nombreTrames; ++numeroTrame) {
        ++angleTeteDegres;
        const bool fautDessiner = numeroTrame != 3 && numeroTrame != 4;
        int couchesSoumises = 0;
        int indexUtilise = -1;

        if (fautDessiner) {
            const CoucheProjection couche{
                Espace::Stage,
                {angleTeteDegres},
                {angleTeteDegres},
                indexImage};

            indexUtilise = couche.indexImage;
            couchesSoumises = 1;
            indexImage = (indexImage + 1) % nombreImages;
        }

        std::cout << numeroTrame << ' ' << (fautDessiner ? "OUI" : "NON")
                  << ' ' << couchesSoumises << ' ';
        if (fautDessiner) {
            std::cout << indexUtilise;
        } else {
            std::cout << '-';
        }
        std::cout << '\n';

        finirTrame(tramesTerminees);
    }

    return tramesTerminees == nombreTrames ? 0 : 1;
}
