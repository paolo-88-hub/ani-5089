#include <cstdlib>
#include <iostream>

long long aimanter(long long position, long long pas) {
    if (pas <= 0) {
        return position;
    }

    const long long absolue = std::llabs(position);
    const long long multiple = ((2 * absolue + pas) / (2 * pas)) * pas;
    return position < 0 ? -multiple : multiple;
}

int main() {
    long long pasA = 0;
    long long pasB = 0;
    int nombrePositions = 0;

    if (!(std::cin >> pasA >> pasB >> nombrePositions)) {
        return 0;
    }

    long long deplaces = 0;
    long long ecartTotal = 0;

    for (int i = 0; i < nombrePositions; ++i) {
        long long position = 0;
        std::cin >> position;

        const long long aimanteeA = aimanter(position, pasA);
        const long long aimanteeB = aimanter(position, pasB);

        if (aimanteeA != position) {
            ++deplaces;
        }
        ecartTotal += std::llabs(position - aimanteeA);

        std::cout << position << ' ' << aimanteeA << ' ' << aimanteeB << '\n';
    }

    std::cout << "DEPLACES " << deplaces << '\n';
    std::cout << "ECART " << ecartTotal << '\n';
    return 0;
}
