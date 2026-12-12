#include <cstdlib>
#include <iostream>

int main() {
    long long zone;
    long long maximum;
    if (!(std::cin >> zone >> maximum)) {
        return 0;
    }

    int nombreValeurs;
    std::cin >> nombreValeurs;

    long long morts = 0;
    long long ecartTotal = 0;

    for (int i = 0; i < nombreValeurs; ++i) {
        long long manche;
        std::cin >> manche;

        const long long absolu = std::llabs(manche);
        long long vitesseSeuillee = 0;
        long long vitesseRetiree = 0;

        if (absolu < zone) {
            ++morts;
        } else {
            vitesseSeuillee = maximum * absolu / 1000;

            if (zone == 1000) {
                vitesseRetiree = maximum;
            } else {
                vitesseRetiree =
                    maximum * (absolu - zone) / (1000 - zone);
            }
        }

        if (manche < 0) {
            vitesseSeuillee = -vitesseSeuillee;
            vitesseRetiree = -vitesseRetiree;
        }

        const long long difference =
            std::llabs(vitesseSeuillee - vitesseRetiree);
        ecartTotal += difference;

        std::cout << vitesseSeuillee << ' ' << vitesseRetiree << '\n';
    }

    std::cout << "MORTS " << morts << '\n';
    std::cout << "ECART " << ecartTotal << '\n';
    return 0;
}
