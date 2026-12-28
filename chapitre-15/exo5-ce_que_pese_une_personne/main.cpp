#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct CasDebit {
    std::string nom;
    long long personnes;
    long long cadence;
};

int main() {
    long long octetsPose;
    long long posesParPersonne;
    long long entete;
    if (!(std::cin >> octetsPose >> posesParPersonne >> entete)) {
        return 0;
    }

    int nombreCas;
    std::cin >> nombreCas;

    std::vector<CasDebit> cas;
    cas.reserve(nombreCas);
    for (int i = 0; i < nombreCas; ++i) {
        CasDebit entree;
        std::cin >> entree.nom >> entree.personnes >> entree.cadence;
        cas.push_back(entree);
    }

    const long long poidsParPersonne = octetsPose * posesParPersonne + entete;
    long long maximum = 0;
    long long minimum = 0;

    for (int i = 0; i < nombreCas; ++i) {
        const CasDebit& entree = cas[i];
        const long long debit = poidsParPersonne * entree.personnes * entree.cadence;
        const long long centiemesKiloOctet = debit * 100 / 1024;

        std::cout << entree.nom << ' ' << poidsParPersonne << ' ' << debit << ' '
                  << centiemesKiloOctet << '\n';

        if (i == 0) {
            minimum = debit;
            maximum = debit;
        } else {
            maximum = std::max(maximum, debit);
            minimum = std::min(minimum, debit);
        }
    }

    long long rapport = 0;
    if (nombreCas > 0 && minimum != 0) {
        rapport = maximum * 100 / minimum;
    }

    std::cout << "MAXIMUM " << maximum << '\n';
    std::cout << "RAPPORT " << rapport << '\n';
    return 0;
}
