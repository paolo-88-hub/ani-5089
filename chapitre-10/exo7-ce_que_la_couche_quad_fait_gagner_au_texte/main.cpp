#include <iostream>
#include <string>

int main() {
    long long rendementRendu = 0;
    long long rendementDeformation = 0;
    long long rendementReprojection = 0;
    long long seuil = 0;
    if (!(std::cin >> rendementRendu >> rendementDeformation >>
          rendementReprojection >> seuil)) {
        return 0;
    }

    int nombrePanneaux = 0;
    if (!(std::cin >> nombrePanneaux) || nombrePanneaux < 0) {
        return 0;
    }

    int nombreGagnes = 0;
    int nombrePerdus = 0;

    for (int i = 0; i < nombrePanneaux; ++i) {
        std::string nom;
        long long pixels = 0;
        if (!(std::cin >> nom >> pixels)) {
            return 0;
        }

        long long pixelsScene = pixels * rendementRendu / 1000;
        pixelsScene = pixelsScene * rendementDeformation / 1000;
        pixelsScene = pixelsScene * rendementReprojection / 1000;

        const bool lisibleScene = pixelsScene >= seuil;
        const bool lisibleQuad = pixels >= seuil;

        if (!lisibleScene && lisibleQuad) {
            ++nombreGagnes;
        }
        if (lisibleScene && !lisibleQuad) {
            ++nombrePerdus;
        }

        std::cout << nom << ' ' << pixelsScene << ' ' << pixels << ' '
                  << (lisibleScene ? "LISIBLE" : "FLOU") << ' '
                  << (lisibleQuad ? "LISIBLE" : "FLOU") << '\n';
    }

    std::cout << "GAGNES " << nombreGagnes << '\n';
    std::cout << "PERDUS " << nombrePerdus << '\n';
    return 0;
}
