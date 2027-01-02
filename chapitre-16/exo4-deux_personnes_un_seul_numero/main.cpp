#include <iostream>
#include <set>
#include <utility>

int main() {
    long long base = 0;
    int nombreElements = 0;
    if (!(std::cin >> base >> nombreElements)) {
        return 0;
    }

    std::set<long long> identifiantsVus;
    std::set<long long> numerosLocauxVus;
    int collisionsEvitees = 0;
    int doublons = 0;

    for (int i = 0; i < nombreElements; ++i) {
        long long participant = 0;
        long long local = 0;
        std::cin >> participant >> local;

        const long long identifiant = participant * base + local;
        const bool nouvelIdentifiant = identifiantsVus.insert(identifiant).second;
        const bool nouveauNumeroLocal = numerosLocauxVus.insert(local).second;

        if (!nouvelIdentifiant) {
            ++doublons;
            std::cout << participant << ' ' << local << ' ' << local << ' '
                      << identifiant << " DOUBLON\n";
        } else if (!nouveauNumeroLocal) {
            ++collisionsEvitees;
            std::cout << participant << ' ' << local << ' ' << local << ' '
                      << identifiant << " COLLISION EVITEE\n";
        } else {
            std::cout << participant << ' ' << local << ' ' << local << ' '
                      << identifiant << " OK\n";
        }
    }

    std::cout << "COLLISIONS EVITEES " << collisionsEvitees << '\n';
    std::cout << "DOUBLONS " << doublons << '\n';
    return 0;
}
