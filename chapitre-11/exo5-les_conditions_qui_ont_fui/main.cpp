#include <iostream>
#include <string>

int main() {
    int nombreFichiers = 0;
    if (!(std::cin >> nombreFichiers) || nombreFichiers < 0) {
        return 0;
    }

    int nombreFuites = 0;
    long long totalBranches = 0;

    for (int i = 0; i < nombreFichiers; ++i) {
        std::string nomFichier;
        std::string zone;
        int branches = 0;
        if (!(std::cin >> nomFichier >> zone >> branches)) {
            return 0;
        }

        totalBranches += branches;

        std::string verdict = "OK";
        if (branches > 0) {
            if (zone == "FABRIQUE") {
                if (branches > 1) {
                    verdict = "TROP";
                }
            } else if (zone == "INIT") {
                if (branches > 3) {
                    verdict = "TROP";
                }
            } else if (zone == "BOUCLE" || zone == "SCENE") {
                verdict = "A FUI";
                ++nombreFuites;
            }
        }

        std::cout << nomFichier << ' ' << verdict << '\n';
    }

    std::cout << "FUITES " << nombreFuites << '\n';
    std::cout << "BRANCHES " << totalBranches << '\n';
    return 0;
}
