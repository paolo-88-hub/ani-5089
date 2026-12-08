#include <iostream>
#include <string>

int main() {
    int nombreCas = 0;
    if (!(std::cin >> nombreCas) || nombreCas < 0) {
        return 0;
    }

    int nombreDerives = 0;
    int nombreLents = 0;

    for (int i = 0; i < nombreCas; ++i) {
        std::string nom;
        long long pasMicrosecondes = 0;
        long long vitesseMilliUnitesParSeconde = 0;
        long long nombreTrames = 0;
        long long nombreYeux = 0;
        if (!(std::cin >> nom >> pasMicrosecondes >>
              vitesseMilliUnitesParSeconde >> nombreTrames >> nombreYeux)) {
            return 0;
        }

        const long long positionJuste =
            vitesseMilliUnitesParSeconde * pasMicrosecondes * nombreTrames /
            1000000;
        const long long positionFautive =
            vitesseMilliUnitesParSeconde * pasMicrosecondes * nombreTrames *
            nombreYeux / 1000000;
        const long long pasCorrige = pasMicrosecondes / 2;
        const long long positionRemede =
            vitesseMilliUnitesParSeconde * pasCorrige * nombreTrames / 1000000;

        if (positionFautive != positionJuste) {
            ++nombreDerives;
        }
        if (positionRemede < positionJuste) {
            ++nombreLents;
        }

        std::cout << nom << ' ' << positionJuste << ' ' << positionFautive
                  << ' ' << positionRemede << '\n';
    }

    std::cout << "DERIVES " << nombreDerives << '\n';
    std::cout << "LENTS " << nombreLents << '\n';
    return 0;
}
