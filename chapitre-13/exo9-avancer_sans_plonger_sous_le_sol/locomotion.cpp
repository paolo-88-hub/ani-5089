#include <algorithm>
#include <cmath>
#include <vector>

struct Vec3 {
    float x;
    float y;
    float z;
};

struct AxesManche {
    float horizontal;
    float avant;
};

struct PosesSuiviesPourLeRendu {
    Vec3 tete;
    std::vector<Vec3> mains;
    std::vector<Vec3> articulations;
    std::vector<Vec3> objetsTenus;
};

Vec3 deplacementNaturelFautif(Vec3 avantDuRegard,
                              Vec3 droiteDuRegard,
                              AxesManche manche,
                              float dt,
                              Vec3 decalageMonde) {
    constexpr float vitesseMetresParSeconde = 2.5F;
    const float pas = vitesseMetresParSeconde * dt;
    decalageMonde.x +=
        (avantDuRegard.x * manche.avant +
         droiteDuRegard.x * manche.horizontal) * pas;
    decalageMonde.y +=
        (avantDuRegard.y * manche.avant +
         droiteDuRegard.y * manche.horizontal) * pas;
    decalageMonde.z +=
        (avantDuRegard.z * manche.avant +
         droiteDuRegard.z * manche.horizontal) * pas;
    return decalageMonde;
}

// Version fautive : utiliser directement l'avant et la droite inclinés
// par la tête ajoute une composante verticale, et le mouvement roule avec
// l'inclinaison de la tête. Aucun garde-fou ne protège le regard vertical.
// deplacementNaturelFautif conserve volontairement ce calcul pour comparer
// les deux comportements dans la démo MaSalle.

Vec3 mettreAJourDecalageMonde(Vec3 directionDuRegard,
                             AxesManche manche,
                             float dt,
                             Vec3 decalageMonde) {
    constexpr float vitesseMetresParSeconde = 2.5F;
    constexpr float seuilRegardVertical = 1.0e-4F;
    constexpr float pasMaximumSecondes = 0.05F;

    // Aplatir le regard : le déplacement reste dans le plan du sol.
    Vec3 avantAplati{directionDuRegard.x, 0.0F, directionDuRegard.z};
    const float longueur = std::sqrt(
        avantAplati.x * avantAplati.x + avantAplati.z * avantAplati.z);

    // Éviter une division par zéro si l'utilisateur regarde à la verticale.
    if (longueur <= seuilRegardVertical) {
        return decalageMonde;
    }

    // Renormaliser après projection pour garder une vitesse constante.
    avantAplati.x /= longueur;
    avantAplati.z /= longueur;

    // Quart de tour horizontal : la droite ne reprend pas l'inclinaison
    // de la tête.
    const Vec3 droiteAplatie{-avantAplati.z, 0.0F, avantAplati.x};

    // Limiter le temps évite un grand saut après une pause ou un décrochage.
    const float dtBorne = std::clamp(dt, 0.0F, pasMaximumSecondes);
    const float distance = vitesseMetresParSeconde * dtBorne;
    decalageMonde.x +=
        (avantAplati.x * manche.avant +
         droiteAplatie.x * manche.horizontal) * distance;
    decalageMonde.z +=
        (avantAplati.z * manche.avant +
         droiteAplatie.z * manche.horizontal) * distance;
    return decalageMonde;
}

Vec3 appliquerDecalageMonde(Vec3 positionSuivie, Vec3 decalageMonde) {
    return {
        positionSuivie.x + decalageMonde.x,
        positionSuivie.y + decalageMonde.y,
        positionSuivie.z + decalageMonde.z
    };
}

PosesSuiviesPourLeRendu preparerPosesPourRendu(
    const PosesSuiviesPourLeRendu& posesSuivies,
    Vec3 decalageMonde) {
    PosesSuiviesPourLeRendu posesRendu = posesSuivies;
    posesRendu.tete = appliquerDecalageMonde(posesSuivies.tete, decalageMonde);

    for (std::size_t i = 0; i < posesSuivies.mains.size(); ++i) {
        posesRendu.mains[i] =
            appliquerDecalageMonde(posesSuivies.mains[i], decalageMonde);
    }
    for (std::size_t i = 0; i < posesSuivies.articulations.size(); ++i) {
        posesRendu.articulations[i] =
            appliquerDecalageMonde(posesSuivies.articulations[i], decalageMonde);
    }
    for (std::size_t i = 0; i < posesSuivies.objetsTenus.size(); ++i) {
        posesRendu.objetsTenus[i] =
            appliquerDecalageMonde(posesSuivies.objetsTenus[i], decalageMonde);
    }

    // Les objets fixes de la salle gardent leur transformation dans le monde.
    return posesRendu;
}
