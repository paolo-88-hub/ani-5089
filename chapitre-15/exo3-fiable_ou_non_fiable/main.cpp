#include <iostream>
#include <string>

int main() {
    int nombreDonnees;
    if (!(std::cin >> nombreDonnees)) {
        return 0;
    }

    int fautes = 0;
    int correctes = 0;

    for (int i = 0; i < nombreDonnees; ++i) {
        std::string donnee;
        std::string canal;
        std::cin >> donnee >> canal;

        std::string nature;
        std::string verdict;

        if (donnee == "POSE_TETE" || donnee == "POSE_MAINS") {
            nature = "ETAT";
            if (canal == "NON_FIABLE") {
                verdict = "OK";
                ++correctes;
            } else {
                verdict = "TROP CHER";
                ++fautes;
            }
        } else if (donnee == "OBJET_PRIS" || donnee == "MUR_POSE" || donnee == "ARRIVEE") {
            nature = "EVENEMENT";
            if (canal == "FIABLE") {
                verdict = "OK";
                ++correctes;
            } else {
                verdict = "PERDU UN JOUR";
                ++fautes;
            }
        } else {
            nature = "INCONNUE";
            verdict = "INCONNU";
        }

        std::cout << donnee << ' ' << nature << ' ' << verdict << '\n';
    }

    std::cout << "FAUTES " << fautes << '\n';
    std::cout << "CORRECTES " << correctes << '\n';
    return 0;
}
