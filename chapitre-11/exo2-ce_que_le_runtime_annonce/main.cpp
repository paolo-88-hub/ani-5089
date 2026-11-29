#include <iostream>
#include <string>
#include <unordered_set>

int main() {
    int nombreExtensions = 0;
    if (!(std::cin >> nombreExtensions) || nombreExtensions < 0) {
        return 0;
    }

    std::unordered_set<std::string> extensionsOffertes;
    for (int i = 0; i < nombreExtensions; ++i) {
        std::string extension;
        if (!(std::cin >> extension)) {
            return 0;
        }
        extensionsOffertes.insert(extension);
    }

    int nombreFonctionnalites = 0;
    if (!(std::cin >> nombreFonctionnalites) || nombreFonctionnalites < 0) {
        return 0;
    }

    int nombreRenoncees = 0;
    for (int i = 0; i < nombreFonctionnalites; ++i) {
        std::string nom;
        std::string extensionRequise;
        if (!(std::cin >> nom >> extensionRequise)) {
            return 0;
        }

        const bool disponible =
            extensionsOffertes.find(extensionRequise) != extensionsOffertes.end();
        if (!disponible) {
            ++nombreRenoncees;
        }

        std::cout << nom << ' '
                  << (disponible ? "DISPONIBLE" : "RENONCEE") << '\n';
    }

    std::cout << "OFFERTES " << nombreExtensions << '\n';
    std::cout << "RENONCEES " << nombreRenoncees << '\n';
    return 0;
}
