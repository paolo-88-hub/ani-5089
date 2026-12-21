#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t tailleSalle = 0;
    int nombreSons = 0;
    if (!(std::cin >> tailleSalle >> nombreSons)) {
        return 0;
    }

    int fautes = 0;
    int correctes = 0;
    const std::int64_t porteeMaximale = 5 * tailleSalle;

    for (int i = 0; i < nombreSons; ++i) {
        std::string son;
        int spatialise = 0;
        std::int64_t portee = 0;
        std::cin >> son >> spatialise >> portee;

        bool doitEtreSpatialise = false;
        bool sonConnu = true;
        if (son == "PORTE_QUI_GRINCE" || son == "PAS_DANS_LE_COULOIR" || son == "PLUIE") {
            doitEtreSpatialise = true;
        } else if (son == "MUSIQUE_AMBIANCE" || son == "CLIC_INTERFACE" || son == "VOIX_NARRATION") {
            doitEtreSpatialise = false;
        } else {
            sonConnu = false;
        }

        std::string verdict;
        if (!sonConnu) {
            verdict = "INCONNU";
        } else if (doitEtreSpatialise && spatialise == 0) {
            verdict = "A SPATIALISER";
            ++fautes;
        } else if (!doitEtreSpatialise && spatialise != 0) {
            verdict = "SPATIALISE A TORT";
            ++fautes;
        } else if (doitEtreSpatialise && portee > porteeMaximale) {
            verdict = "PORTEE TROP GRANDE";
            ++fautes;
        } else {
            verdict = "OK";
            ++correctes;
        }

        std::cout << son << ' ' << verdict << '\n';
    }

    std::cout << "FAUTES " << fautes << '\n';
    std::cout << "CORRECTES " << correctes << '\n';
    return 0;
}
