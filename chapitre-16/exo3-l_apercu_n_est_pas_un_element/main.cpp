#include <iostream>

int main() {
    int nombreImages = 0;
    if (!(std::cin >> nombreImages)) {
        return 0;
    }

    bool enCours = false;
    long long depart = 0;
    long long courant = 0;
    int murs = 0;
    int apercus = 0;

    for (int numero = 1; numero <= nombreImages; ++numero) {
        int bouton = 0;
        int front = 0;
        long long vise = 0;
        std::cin >> bouton >> front >> vise;

        std::cout << numero << ' ';
        if (bouton != 0 && front != 0) {
            depart = vise;
            courant = vise;
            enCours = true;
            std::cout << "DEPART " << depart << '\n';
        } else if (enCours && bouton != 0) {
            courant = vise;
            ++apercus;
            std::cout << "APERCU " << depart << ' ' << courant << '\n';
        } else if (enCours) {
            ++murs;
            enCours = false;
            std::cout << "MUR " << depart << ' ' << courant << '\n';
        } else {
            std::cout << "RIEN\n";
        }
    }

    std::cout << "MURS " << murs << '\n';
    std::cout << "APERCUS " << apercus << '\n';
    return 0;
}
