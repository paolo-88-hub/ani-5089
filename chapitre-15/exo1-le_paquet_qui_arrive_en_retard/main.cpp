#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    int nombrePaquets;
    if (!(std::cin >> nombrePaquets)) {
        return 0;
    }

    std::unordered_map<std::string, int> dernierNumeroParExpediteur;
    int appliques = 0;
    int jetes = 0;

    for (int ordre = 1; ordre <= nombrePaquets; ++ordre) {
        std::string expediteur;
        int numero;
        std::cin >> expediteur >> numero;

        int& dernierNumero = dernierNumeroParExpediteur[expediteur];
        if (numero > dernierNumero) {
            dernierNumero = numero;
            ++appliques;
            std::cout << ordre << ' ' << expediteur << ' ' << numero << " APPLIQUE\n";
        } else {
            ++jetes;
            std::cout << ordre << ' ' << expediteur << ' ' << numero << " JETE\n";
        }
    }

    std::cout << "APPLIQUES " << appliques << '\n';
    std::cout << "JETES " << jetes << '\n';
    return 0;
}
