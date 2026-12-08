#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    long long budget;
    int nombreDurees;

    if (!(std::cin >> budget >> nombreDurees)) {
        return 0;
    }

    std::vector<long long> durees;
    durees.reserve(nombreDurees);

    long long somme = 0;
    long long maximum = 0;
    int depassements = 0;
    int suiteActuelle = 0;
    int pireSuite = 0;

    for (int i = 0; i < nombreDurees; ++i) {
        long long duree;
        std::cin >> duree;
        durees.push_back(duree);

        somme += duree;
        if (i == 0 || duree > maximum) {
            maximum = duree;
        }

        if (duree > budget) {
            ++depassements;
            ++suiteActuelle;
            if (suiteActuelle > pireSuite) {
                pireSuite = suiteActuelle;
            }
        } else {
            suiteActuelle = 0;
        }
    }

    long long moyenne = 0;
    long long mediane = 0;

    if (!durees.empty()) {
        moyenne = somme / nombreDurees;

        std::vector<long long> dureesTriees = durees;
        std::sort(dureesTriees.begin(), dureesTriees.end());

        const int milieu = nombreDurees / 2;
        if (nombreDurees % 2 == 1) {
            mediane = dureesTriees[milieu];
        } else {
            mediane = (dureesTriees[milieu - 1] + dureesTriees[milieu]) / 2;
        }
    }

    std::cout << "MOYENNE " << moyenne << '\n';
    std::cout << "MEDIANE " << mediane << '\n';
    std::cout << "MAXIMUM " << maximum << '\n';
    std::cout << "DEPASSEMENTS " << depassements << '\n';
    std::cout << "PIRE SUITE " << pireSuite << '\n';
    return 0;
}
