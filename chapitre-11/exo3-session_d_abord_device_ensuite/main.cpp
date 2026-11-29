#include <iostream>
#include <string>

int main() {
    int nombreGestes = 0;
    if (!(std::cin >> nombreGestes) || nombreGestes < 0) {
        return 0;
    }

    bool sessionExiste = false;
    bool exigencesDemandees = false;
    bool deviceExiste = false;
    bool deviceComplet = false;
    int nombreFautes = 0;
    int repli = 0;

    for (int numero = 1; numero <= nombreGestes; ++numero) {
        std::string geste;
        if (!(std::cin >> geste)) {
            return 0;
        }

        std::string verdict = "OK";

        if (geste == "SESSION") {
            if (sessionExiste) {
                verdict = "DEJA CREEE";
            } else {
                sessionExiste = true;
            }
        } else if (geste == "EXIGENCES") {
            if (!sessionExiste) {
                verdict = "PAS DE SESSION";
            } else {
                exigencesDemandees = true;
            }
        } else if (geste == "DEVICE") {
            if (deviceExiste) {
                verdict = "DEJA CREE";
            } else if (!sessionExiste) {
                verdict = "SANS SESSION";
            } else {
                deviceExiste = true;
                if (!exigencesDemandees) {
                    deviceComplet = false;
                    verdict = "EXIGENCES IGNOREES";
                } else {
                    deviceComplet = true;
                }
            }
        } else if (geste == "LIER") {
            if (!deviceExiste) {
                verdict = "PAS DE DEVICE";
            } else if (!deviceComplet) {
                verdict = "LIAISON ECHOUE";
                repli = 1;
            }
        } else {
            verdict = "GESTE INCONNU";
        }

        if (verdict != "OK") {
            ++nombreFautes;
        }

        std::cout << numero << ' ' << geste << ' ' << verdict << '\n';
    }

    std::cout << "FAUTES " << nombreFautes << '\n';
    std::cout << "REPLI " << repli << '\n';
    return 0;
}
