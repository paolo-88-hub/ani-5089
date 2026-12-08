#include <iostream>
#include <string>

long long debitPixels(long long largeur, long long hauteur,
                      long long yeux, long long hertz) {
    return largeur * hauteur * yeux * hertz;
}

int main() {
    long long refLargeur;
    long long refHauteur;
    long long refYeux;
    long long refHertz;
    int nombreAffichages;

    if (!(std::cin >> refLargeur >> refHauteur >> refYeux >> refHertz
                  >> nombreAffichages)) {
        return 0;
    }

    const long long debitReference =
        debitPixels(refLargeur, refHauteur, refYeux, refHertz);
    int plusLourds = 0;

    for (int i = 0; i < nombreAffichages; ++i) {
        std::string nom;
        long long largeur;
        long long hauteur;
        long long yeux;
        long long hertz;
        std::cin >> nom >> largeur >> hauteur >> yeux >> hertz;

        const long long debit = debitPixels(largeur, hauteur, yeux, hertz);
        const long long rapport = (debitReference == 0)
                                      ? 0
                                      : debit * 100 / debitReference;

        if (rapport >= 200) {
            ++plusLourds;
        }

        std::cout << nom << ' ' << debit << ' ' << rapport << '\n';
    }

    std::cout << "REFERENCE " << debitReference << '\n';
    std::cout << "PLUS LOURDS " << plusLourds << '\n';
    return 0;
}
