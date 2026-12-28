#include <cstdlib>
#include <iostream>
#include <vector>

int main() {
    int imagesEntrePaquets;
    int nombrePositions;
    if (!(std::cin >> imagesEntrePaquets >> nombrePositions)) {
        return 0;
    }

    std::vector<long long> positions(nombrePositions);
    for (long long& position : positions) {
        std::cin >> position;
    }

    long long plusGrandSaut = 0;
    for (int i = 1; i < nombrePositions; ++i) {
        const long long ecart = std::llabs(positions[i] - positions[i - 1]);
        if (ecart > plusGrandSaut) {
            plusGrandSaut = ecart;
        }
    }

    int nombreImagesAffichees = 0;
    for (int segment = 0; segment + 1 < nombrePositions; ++segment) {
        const long long depart = positions[segment];
        const long long arrivee = positions[segment + 1];
        const long long difference = arrivee - depart;

        for (int i = 0; i < imagesEntrePaquets; ++i) {
            const long long fraction = static_cast<long long>(i) * 1000 / imagesEntrePaquets;
            const long long position = depart + difference * i / imagesEntrePaquets;
            std::cout << nombreImagesAffichees << ' ' << fraction << ' ' << position << '\n';
            ++nombreImagesAffichees;
        }
    }

    if (nombrePositions > 0) {
        std::cout << nombreImagesAffichees << " 1000 " << positions.back() << '\n';
        ++nombreImagesAffichees;
    }

    std::cout << "IMAGES " << nombreImagesAffichees << '\n';
    std::cout << "SAUT " << plusGrandSaut << '\n';
    return 0;
}
