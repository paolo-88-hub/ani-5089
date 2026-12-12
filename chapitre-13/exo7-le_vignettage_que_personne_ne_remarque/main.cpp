#include <algorithm>
#include <iostream>

int main() {
    long long maxi;
    long long duree;
    long long pas;
    if (!(std::cin >> maxi >> duree >> pas)) {
        return 0;
    }

    int nombreImages;
    std::cin >> nombreImages;

    long long pasIntensite = 0;
    if (maxi > 0) {
        pasIntensite = duree > 0 ? maxi * pas / duree : maxi;
        pasIntensite = std::max(1LL, pasIntensite);
    }

    long long intensite = 0;
    int premiereImagePleine = 0;
    int imagesPleines = 0;

    for (int image = 1; image <= nombreImages; ++image) {
        int deplacement;
        std::cin >> deplacement;

        if (deplacement != 0) {
            intensite = std::min(maxi, intensite + pasIntensite);
        } else {
            intensite = std::max(0LL, intensite - pasIntensite);
        }

        if (intensite == maxi) {
            if (premiereImagePleine == 0) {
                premiereImagePleine = image;
            }
            ++imagesPleines;
        }

        std::cout << image << ' ' << intensite << '\n';
    }

    std::cout << "PLEIN " << premiereImagePleine << '\n';
    std::cout << "PLEINES " << imagesPleines << '\n';
    return 0;
}
