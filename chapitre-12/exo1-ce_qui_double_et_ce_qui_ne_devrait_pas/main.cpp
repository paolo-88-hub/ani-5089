#include <iostream>
#include <string>

int main() {
    int nombrePostes = 0;
    if (!(std::cin >> nombrePostes) || nombrePostes < 0) {
        return 0;
    }

    long long totalMono = 0;
    long long totalStereo = 0;

    for (int i = 0; i < nombrePostes; ++i) {
        std::string nom;
        long long cout = 0;
        int dependDuPointDeVue = 0;
        if (!(std::cin >> nom >> cout >> dependDuPointDeVue)) {
            return 0;
        }

        const long long coutStereo =
            dependDuPointDeVue == 1 ? cout * 2 : cout;
        totalMono += cout;
        totalStereo += coutStereo;

        std::cout << nom << ' ' << coutStereo << '\n';
    }

    const long long totalFautif = totalMono * 2;
    const long long gaspille = totalFautif - totalStereo;

    std::cout << "MONO " << totalMono << '\n';
    std::cout << "STEREO " << totalStereo << '\n';
    std::cout << "FAUTIF " << totalFautif << '\n';
    std::cout << "GASPILLE " << gaspille << '\n';
    return 0;
}
