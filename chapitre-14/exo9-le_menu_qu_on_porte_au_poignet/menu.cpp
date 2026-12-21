#include <cmath>

namespace menu_vr {

constexpr float seuilPaumeVersVisage = 0.75f;
constexpr float longueurRayonMetres = 2.0f;
constexpr float demiLargeurBoutonMetres = 0.16f;
constexpr float demiHauteurBoutonMetres = 0.055f;

struct Vecteur3 {
    float x;
    float y;
    float z;
};

Vecteur3 operator+(Vecteur3 a, Vecteur3 b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

Vecteur3 operator-(Vecteur3 a, Vecteur3 b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

Vecteur3 operator*(Vecteur3 v, float echelle) {
    return {v.x * echelle, v.y * echelle, v.z * echelle};
}

float produitScalaire(Vecteur3 a, Vecteur3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

float longueur(Vecteur3 v) {
    return std::sqrt(produitScalaire(v, v));
}

Vecteur3 normaliser(Vecteur3 v) {
    const float norme = longueur(v);
    return (norme > 1e-6f) ? v * (1.0f / norme) : Vecteur3{0.0f, 0.0f, 0.0f};
}

struct Quaternion {
    float w;
    float x;
    float y;
    float z;
};

Quaternion multiplier(Quaternion a, Quaternion b) {
    return {
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w
    };
}

Vecteur3 tourner(Quaternion rotation, Vecteur3 v) {
    const Quaternion vecteur{0.0f, v.x, v.y, v.z};
    const Quaternion inverse{rotation.w, -rotation.x, -rotation.y, -rotation.z};
    const Quaternion resultat = multiplier(multiplier(rotation, vecteur), inverse);
    return {resultat.x, resultat.y, resultat.z};
}

struct Pose {
    Vecteur3 position;
    Quaternion orientation;
};

// Composition: le decalage local reste attache a la pose de paume.
Pose composer(Pose parent, Pose locale) {
    return {
        parent.position + tourner(parent.orientation, locale.position),
        multiplier(parent.orientation, locale.orientation)
    };
}

struct Rayon {
    Vecteur3 origine;
    Vecteur3 direction;
    Vecteur3 extremite;
    bool visible;
};

Rayon rayonDepuisPoseDeVisee(const Pose &poseDeVisee) {
    const Vecteur3 direction = normaliser(tourner(poseDeVisee.orientation,
                                                   {0.0f, 0.0f, -1.0f}));
    return {poseDeVisee.position, direction,
            poseDeVisee.position + direction * longueurRayonMetres, true};
}

struct Bouton {
    float centreX;
    float centreY;
};

bool rayonToucheBouton(const Rayon &rayon, const Pose &panneau, Bouton bouton) {
    const Quaternion inverse{panneau.orientation.w, -panneau.orientation.x,
                             -panneau.orientation.y, -panneau.orientation.z};
    const Vecteur3 origineLocale = tourner(inverse, rayon.origine - panneau.position);
    const Vecteur3 directionLocale = tourner(inverse, rayon.direction);
    if (std::fabs(directionLocale.z) < 1e-6f) {
        return false;
    }

    const float distance = -origineLocale.z / directionLocale.z;
    if (distance < 0.0f) {
        return false;
    }

    const Vecteur3 point = origineLocale + directionLocale * distance;
    return std::fabs(point.x - bouton.centreX) <= demiLargeurBoutonMetres &&
           std::fabs(point.y - bouton.centreY) <= demiHauteurBoutonMetres;
}

struct EtatMenu {
    float alignementPaume;
    bool visible;
    Pose panneau;
    Rayon pointeur;
    bool survolBouton;
    bool vibrationCourte;
};

EtatMenu actualiser(const Pose &paumeGauche,
                    const Pose &tete,
                    const Pose &viseeMainDroite,
                    Bouton boutonCible) {
    // La normale +Z de la paume doit pointer vers le visage.
    const Vecteur3 normalePaume = tourner(paumeGauche.orientation,
                                          {0.0f, 0.0f, 1.0f});
    const Vecteur3 versVisage = normaliser(tete.position - paumeGauche.position);
    const float alignement = produitScalaire(normalePaume, versVisage);
    const bool visible = alignement > seuilPaumeVersVisage;

    const Pose decalageAuDessusDeLaPaume{
        {0.0f, 0.12f, 0.08f}, {1.0f, 0.0f, 0.0f, 0.0f}
    };
    const Pose panneau = composer(paumeGauche, decalageAuDessusDeLaPaume);

    // Le rayon part explicitement de la pose de visee de la main droite.
    const Rayon pointeur = rayonDepuisPoseDeVisee(viseeMainDroite);
    const bool survol = visible && rayonToucheBouton(pointeur, panneau, boutonCible);
    return {alignement, visible, panneau, pointeur, survol, survol};
}

} // namespace menu_vr

int main() {
    using namespace menu_vr;

    const Pose tete{{0.0f, 1.65f, 0.0f}, {1.0f, 0.0f, 0.0f, 0.0f}};
    const Pose paumeTournee{{-0.10f, 1.20f, -0.30f}, {1.0f, 0.0f, 0.0f, 0.0f}};
    const Pose paumeBaissee{{-0.10f, 1.20f, -0.30f}, {0.0f, 1.0f, 0.0f, 0.0f}};
    const Pose viseeDroite{{-0.10f, 1.32f, 0.30f}, {1.0f, 0.0f, 0.0f, 0.0f}};
    const Bouton boutonCentral{0.0f, 0.0f};

    const EtatMenu ouvert = actualiser(paumeTournee, tete, viseeDroite, boutonCentral);
    const EtatMenu range = actualiser(paumeBaissee, tete, viseeDroite, boutonCentral);
    return (ouvert.visible && !range.visible && ouvert.pointeur.visible) ? 0 : 1;
}
