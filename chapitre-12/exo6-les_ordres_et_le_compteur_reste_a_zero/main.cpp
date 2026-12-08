#include <algorithm>
#include <iostream>
#include <string>

int main() {
    int nombreSalles;
    if (!(std::cin >> nombreSalles)) {
        return 0;
    }

    long long economises = 0;
    int suspectes = 0;

    for (int i = 0; i < nombreSalles; ++i) {
        std::string nom;
        long long objets;
        long long groupes;
        long long elimines;
        std::cin >> nom >> objets >> groupes >> elimines;

        const long long restants = std::max(0LL, objets - elimines);
        const long long groupesEmployes = std::min(groupes, restants);
        const long long ordresSansInstanciation = restants * 2;
        const long long ordresAvecInstanciation = groupesEmployes * 2;
        const bool aabbAbsentes = (elimines == 0);

        economises += ordresSansInstanciation - ordresAvecInstanciation;
        if (aabbAbsentes) {
            ++suspectes;
        }

        std::cout << nom << ' ' << restants << ' '
                  << ordresSansInstanciation << ' '
                  << ordresAvecInstanciation << ' '
                  << (aabbAbsentes ? "AABB ABSENTES" : "OK") << '\n';
    }

    std::cout << "ECONOMISES " << economises << '\n';
    std::cout << "SUSPECTES " << suspectes << '\n';
    return 0;
}
