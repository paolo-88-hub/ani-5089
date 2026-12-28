#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    long long peremption;
    int nombreHotes;
    if (!(std::cin >> peremption >> nombreHotes)) {
        return 0;
    }

    std::vector<std::string> hotes;
    std::unordered_map<std::string, long long> derniereBalise;
    std::unordered_map<std::string, bool> dejaVu;

    for (int i = 0; i < nombreHotes; ++i) {
        std::string hote;
        std::cin >> hote;
        hotes.push_back(hote);
        dejaVu[hote] = false;
    }

    int nombreBalises;
    std::cin >> nombreBalises;
    for (int i = 0; i < nombreBalises; ++i) {
        long long instant;
        std::string hote;
        std::cin >> instant >> hote;

        const auto trouve = dejaVu.find(hote);
        if (trouve != dejaVu.end()) {
            derniereBalise[hote] = instant;
            trouve->second = true;
        }
    }

    long long maintenant;
    std::cin >> maintenant;

    int visibles = 0;
    int perdus = 0;
    for (const std::string& hote : hotes) {
        if (!dejaVu[hote]) {
            std::cout << hote << " JAMAIS VU\n";
            continue;
        }

        const long long age = maintenant - derniereBalise[hote];
        if (age <= peremption) {
            ++visibles;
            std::cout << hote << ' ' << derniereBalise[hote] << ' ' << age << " VISIBLE\n";
        } else {
            ++perdus;
            std::cout << hote << ' ' << derniereBalise[hote] << ' ' << age << " PERDU\n";
        }
    }

    std::cout << "VISIBLES " << visibles << '\n';
    std::cout << "PERDUS " << perdus << '\n';
    return 0;
}
