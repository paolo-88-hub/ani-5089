#include <array>
#include <iomanip>
#include <iostream>

struct Vue {
    double lacetDegres;
    double champVisionDegres;
};

struct CoucheProjection {
    const char* espace;
    std::array<Vue, 2> vues;
};

int main() {
    // Les matrices de la scène sont calculées avec les vues à 5,0 degrés.
    const std::array<Vue, 2> vuesDuRendu{{{5.0, 90.0}, {5.0, 90.0}}};

    // Pendant le rendu, la tête tourne. À la soumission, sa pose fraîche
    // vaut 6,4 degrés, mais l'image a toujours été dessinée depuis 5,0 degrés.
    const CoucheProjection versionJuste{"STAGE", vuesDuRendu};
    const double lacetReelAffichage = 6.4;
    const double correctionJuste =
        lacetReelAffichage - versionJuste.vues[0].lacetDegres;

    std::cout << std::fixed << std::setprecision(1);
    std::cout << "Version juste : pose soumise = "
              << versionJuste.vues[0].lacetDegres
              << " degres, correction compositeur = " << correctionJuste
              << " degres, erreur residuelle = 0,0 degre.\n";

    /* Version fautive : on redemande les vues juste avant de soumettre.
    nkxr::NkXrView vuesFraiches[2];
    session->LocateViews(stageSpace, frame.predictedDisplayTime, vuesFraiches);
    CoucheProjection versionFautive{"STAGE", vuesFraiches};
    session->EndFrame(frame.predictedDisplayTime, &versionFautive);

    Faux : l'image a ete rendue depuis vuesDuRendu, pas vuesFraiches.
    */
    return 0;
}
