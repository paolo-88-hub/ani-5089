#include <iostream>
#include <string>

int main() {
    long long seuil;
    long long cadenceMin;
    int nombreMachines;

    if (!(std::cin >> seuil >> cadenceMin >> nombreMachines)) {
        return 0;
    }

    int attentes = 0;
    int saines = 0;

    for (int i = 0; i < nombreMachines; ++i) {
        std::string nom;
        long long gpu;
        long long cpu;
        long long cadence;
        std::cin >> nom >> gpu >> cpu >> cadence;

        const bool gpuGrand = gpu >= seuil;
        const bool cpuGrand = cpu >= seuil;
        std::string verdict;

        if (gpuGrand && cpuGrand) {
            verdict = (gpu >= cpu) ? "LES DEUX GPU" : "LES DEUX CPU";
        } else if (gpuGrand) {
            verdict = "CARTE";
        } else if (cpuGrand) {
            verdict = "PROCESSEUR";
        } else if (cadence < cadenceMin) {
            verdict = "ATTENTE";
            ++attentes;
        } else {
            verdict = "RIEN A FAIRE";
            ++saines;
        }

        std::cout << nom << ' ' << verdict << '\n';
    }

    std::cout << "ATTENTES " << attentes << '\n';
    std::cout << "SAINES " << saines << '\n';
    return 0;
}
