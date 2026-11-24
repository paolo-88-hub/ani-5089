#include <iostream>
#include <string>

int main() {
    int nombreSymptomes = 0;
    if (!(std::cin >> nombreSymptomes) || nombreSymptomes < 0) {
        return 0;
    }

    int nombreDiagnostiques = 0;
    int nombreInconnus = 0;

    for (int i = 0; i < nombreSymptomes; ++i) {
        std::string symptome;
        if (!(std::cin >> symptome)) {
            return 0;
        }

        const char* cause = nullptr;
        if (symptome == "BLOQUE_AU_WAIT") {
            cause = "FIN DE TRAME";
        } else if (symptome == "PAS_DE_REPRISE") {
            cause = "FIN SANS RENDU";
        } else if (symptome == "OEIL_NOIR") {
            cause = "CHAINE MANQUANTE";
        } else if (symptome == "TREMBLEMENT") {
            cause = "MAUVAIS INSTANT";
        } else if (symptome == "CORRECTION_DE_TRAVERS") {
            cause = "POSE FRAICHE";
        } else if (symptome == "SCENE_DECALEE") {
            cause = "MAUVAIS ESPACE";
        }

        if (cause == nullptr) {
            std::cout << symptome << " INCONNU\n";
            ++nombreInconnus;
        } else {
            std::cout << symptome << ' ' << cause << '\n';
            ++nombreDiagnostiques;
        }
    }

    std::cout << "DIAGNOSTIQUES " << nombreDiagnostiques << '\n';
    std::cout << "INCONNUS " << nombreInconnus << '\n';
    return 0;
}
