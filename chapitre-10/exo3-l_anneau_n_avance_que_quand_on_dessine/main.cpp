#include <iostream>

int main() {
    int nombreImages = 0;
    int nombreTrames = 0;
    if (!(std::cin >> nombreImages >> nombreTrames) || nombreImages < 0 ||
        nombreTrames < 0) {
        return 0;
    }

    int indexImage = 0;
    int nombreRendues = 0;

    for (int numeroTrame = 1; numeroTrame <= nombreTrames; ++numeroTrame) {
        int fautDessiner = 0;
        if (!(std::cin >> fautDessiner)) {
            return 0;
        }

        if (fautDessiner == 1) {
            std::cout << numeroTrame << " OUI 1 " << indexImage << '\n';
            ++nombreRendues;

            if (nombreImages > 0) {
                indexImage = (indexImage + 1) % nombreImages;
            }
        } else {
            std::cout << numeroTrame << " NON 0 -\n";
        }
    }

    std::cout << "RENDUES " << nombreRendues << '\n';
    std::cout << "FINS " << nombreTrames << '\n';
    return 0;
}
