#include <iostream>
#include <string>
#include <unordered_set>

int main() {
    std::string monIdentifiant;
    int nombrePaquets;
    if (!(std::cin >> monIdentifiant >> nombrePaquets)) {
        return 0;
    }

    std::unordered_set<std::string> participants;
    int mesPaquets = 0;

    for (int i = 0; i < nombrePaquets; ++i) {
        std::string expediteur;
        std::cin >> expediteur;

        if (expediteur == monIdentifiant) {
            ++mesPaquets;
            std::cout << expediteur << " MOI\n";
        } else if (participants.insert(expediteur).second) {
            std::cout << expediteur << " DESSINE\n";
        } else {
            std::cout << expediteur << " DEJA VU\n";
        }
    }

    const int nombreParticipants = static_cast<int>(participants.size());
    std::cout << "PARTICIPANTS " << nombreParticipants << '\n';
    std::cout << "CUBES " << nombreParticipants * 3 << '\n';
    std::cout << "MES PAQUETS " << mesPaquets << '\n';
    return 0;
}
