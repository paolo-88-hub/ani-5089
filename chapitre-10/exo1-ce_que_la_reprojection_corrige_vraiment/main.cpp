#include <iostream>

int main() {
    int nombreCas = 0;
    if (!(std::cin >> nombreCas) || nombreCas < 0) {
        return 0;
    }

    int nombreJustes = 0;
    int nombrePires = 0;

    for (int cas = 0; cas < nombreCas; ++cas) {
        int rendu = 0;
        int reel = 0;
        int soumis = 0;
        if (!(std::cin >> rendu >> reel >> soumis)) {
            return 0;
        }

        const int sansReprojection = rendu - reel;
        const int avecReprojection = rendu - soumis;

        const long long valeurAbsolueSans =
            sansReprojection < 0 ? -static_cast<long long>(sansReprojection)
                                 : sansReprojection;
        const long long valeurAbsolueAvec =
            avecReprojection < 0 ? -static_cast<long long>(avecReprojection)
                                 : avecReprojection;

        const char* verdict = "";
        if (avecReprojection == 0) {
            verdict = "JUSTE";
            ++nombreJustes;
        } else if (valeurAbsolueAvec < valeurAbsolueSans) {
            verdict = "PARTIEL";
        } else if (valeurAbsolueAvec == valeurAbsolueSans) {
            verdict = "SANS EFFET";
        } else {
            verdict = "PIRE";
            ++nombrePires;
        }

        std::cout << "SANS " << sansReprojection << " AVEC "
                  << avecReprojection << ' ' << verdict << '\n';
    }

    std::cout << "JUSTES " << nombreJustes << '\n';
    std::cout << "PIRES " << nombrePires << '\n';
    return 0;
}
