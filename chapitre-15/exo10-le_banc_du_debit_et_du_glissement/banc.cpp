#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string_view>

struct Pose {
    float position[3];
    float orientation[4];
};

struct PacketPose {
    std::uint32_t identifiant;
    std::uint32_t numeroTrame;
    Pose tete;
    Pose mainGauche;
    Pose mainDroite;
};

static_assert(sizeof(Pose) == 28, "Une pose doit occuper 28 octets.");
static_assert(sizeof(PacketPose) == 92, "Le paquet complet doit occuper 92 octets.");

struct Configuration {
    std::string_view nom;
    int personnes;
    int cadence;
};

long long predireAvecBorne(long long position, long long vitesseParMs,
                           long long tempsEcouleMs) {
    const long long tempsPredi = std::clamp(tempsEcouleMs, 0LL, 100LL);
    return position + vitesseParMs * tempsPredi;
}

int main() {
    constexpr std::array<Configuration, 5> configurations{{
        {"deux20", 2, 20},
        {"huit20", 8, 20},
        {"seize20", 16, 20},
        {"huit72", 8, 72},
        {"seize72", 16, 72},
    }};

    constexpr long long octetsParPaquet = sizeof(PacketPose);
    for (const Configuration& configuration : configurations) {
        const long long debit = octetsParPaquet * configuration.personnes * configuration.cadence;
        std::cout << "personnes : " << configuration.personnes
                  << ", cadence : " << configuration.cadence
                  << ", octets : " << octetsParPaquet
                  << ", debit : " << debit << '\n';
    }

    constexpr long long positionDepart = 0;
    constexpr long long positionArrivee = 1000;
    constexpr int intervalles = 10;
    for (int image = 0; image <= intervalles; ++image) {
        const long long fraction = static_cast<long long>(image) * 1000 / intervalles;
        const long long position = positionDepart +
            (positionArrivee - positionDepart) * image / intervalles;
        std::cout << "image : " << image << ", fraction : " << fraction
                  << ", position : " << position << '\n';
    }

    const long long positionPredite100 = predireAvecBorne(500, 2, 100);
    const long long positionPredite250 = predireAvecBorne(500, 2, 250);
    std::cout << "extrapolation 100 ms : " << positionPredite100 << '\n';
    std::cout << "extrapolation 250 ms (bornee) : " << positionPredite250 << '\n';
    return 0;
}

