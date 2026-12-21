#include <array>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

constexpr double pi = 3.14159265358979323846;
constexpr double gainReference = 1000.0;
constexpr double distanceSource = 1.5;
constexpr double demiLargeurTete = 0.09;
constexpr double murX = 0.75;
constexpr double demiOuvertureMur = 0.12;

struct Vecteur3 {
    double x;
    double y;
    double z;
};

Vecteur3 operator+(Vecteur3 a, Vecteur3 b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

Vecteur3 operator-(Vecteur3 a, Vecteur3 b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

Vecteur3 operator*(Vecteur3 v, double facteur) {
    return {v.x * facteur, v.y * facteur, v.z * facteur};
}

double produitScalaire(Vecteur3 a, Vecteur3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

double longueur(Vecteur3 v) {
    return std::sqrt(produitScalaire(v, v));
}

Vecteur3 normaliser(Vecteur3 v) {
    const double norme = longueur(v);
    return norme > 0.0 ? v * (1.0 / norme) : Vecteur3{0.0, 0.0, 0.0};
}

Vecteur3 tournerAutourDeY(Vecteur3 v, double degres) {
    const double angle = degres * pi / 180.0;
    const double cosinus = std::cos(angle);
    const double sinus = std::sin(angle);
    return {cosinus * v.x + sinus * v.z,
            v.y,
            -sinus * v.x + cosinus * v.z};
}

struct Auditeur {
    Vecteur3 position;
    Vecteur3 avant;
    Vecteur3 haut;
};

Auditeur poserAuditeur(double lacet, Vecteur3 decalageMonde) {
    const Vecteur3 avantLocal = tournerAutourDeY({0.0, 0.0, -1.0}, lacet);
    const Vecteur3 hautLocal = tournerAutourDeY({0.0, 1.0, 0.0}, lacet);
    const Vecteur3 origineLocale{0.0, 1.65, 0.0};
    return {origineLocale + decalageMonde,
            normaliser(avantLocal),
            normaliser(hautLocal)};
}

double gainPourCanal(const Auditeur &auditeur, Vecteur3 source, Vecteur3 droite) {
    const Vecteur3 direction = normaliser(source - auditeur.position);
    const double panoramique = produitScalaire(direction, droite);
    const double gain = (1.0 - panoramique) * 0.5;
    return std::round(gain * gainReference);
}

int compterRayonsBloques(Vecteur3 auditeur, Vecteur3 source) {
    // Trois rayons representent le centre et les deux bords de la tete.
    const std::array<double, 3> decalages{-demiLargeurTete, 0.0, demiLargeurTete};
    int bloques = 0;
    for (double decalage : decalages) {
        const Vecteur3 depart = auditeur + Vecteur3{0.0, 0.0, decalage};
        const Vecteur3 direction = source - depart;
        const double t = (murX - depart.x) / direction.x;
        if (t > 0.0 && t < 1.0) {
            const double zAuMur = depart.z + t * direction.z;
            if (std::abs(zAuMur) <= demiOuvertureMur) {
                ++bloques;
            }
        }
    }
    return bloques;
}

} // namespace

int main() {
    const Vecteur3 decalageMonde{0.0, 0.0, 0.0};
    const Vecteur3 source{distanceSource, 1.65, 0.0};
    std::ofstream panoramique("panoramique.txt");
    std::ofstream occlusion("occlusion.txt");
    if (!panoramique || !occlusion) {
        std::cerr << "Impossible de creer les fichiers de releve.\n";
        return 1;
    }

    for (int lacet = 0; lacet < 360; lacet += 45) {
        const Auditeur auditeur = poserAuditeur(static_cast<double>(lacet), decalageMonde);
        const Vecteur3 droite = normaliser(Vecteur3{
            auditeur.avant.y * auditeur.haut.z - auditeur.avant.z * auditeur.haut.y,
            auditeur.avant.z * auditeur.haut.x - auditeur.avant.x * auditeur.haut.z,
            auditeur.avant.x * auditeur.haut.y - auditeur.avant.y * auditeur.haut.x
        });
        const long long gauche = static_cast<long long>(gainPourCanal(auditeur, source, droite));
        const long long droiteGain = static_cast<long long>(gainPourCanal(auditeur, source, droite * -1.0));
        panoramique << "lacet : " << lacet << ", gauche : " << gauche
                    << ", droite : " << droiteGain << '\n';
    }

    const std::array<Vecteur3, 6> positions{{
        {0.0, 1.65, -0.30}, {0.0, 1.65, -0.20}, {0.0, 1.65, -0.10},
        {0.0, 1.65, 0.00}, {0.0, 1.65, 0.10}, {0.0, 1.65, 0.20}
    }};
    for (std::size_t i = 0; i < positions.size(); ++i) {
        const int bloques = compterRayonsBloques(positions[i], source);
        const int valeurOcclusion = bloques * 1000 / 3;
        const int volume = 1000 - valeurOcclusion;
        occlusion << "position : " << i + 1 << ", bloques : " << bloques
                  << ", occlusion : " << valeurOcclusion
                  << ", volume : " << volume << '\n';
    }
}
