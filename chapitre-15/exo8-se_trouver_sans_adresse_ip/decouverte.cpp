#include <chrono>
#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <thread>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
using Socket = SOCKET;
constexpr Socket socketInvalide = INVALID_SOCKET;
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
using Socket = int;
constexpr Socket socketInvalide = -1;
#endif

namespace {
constexpr unsigned short portBalise = 7778;
constexpr unsigned short portJeu = 7777;
constexpr auto intervalleBalise = std::chrono::seconds(1);
constexpr auto delaiExpiration = std::chrono::seconds(5);

struct HoteVisible {
    std::string nom;
    std::chrono::steady_clock::time_point derniereBalise;
};

void fermerSocket(Socket socket) {
#ifdef _WIN32
    closesocket(socket);
#else
    close(socket);
#endif
}

bool rendreNonBloquant(Socket socket) {
#ifdef _WIN32
    u_long nonBloquant = 1;
    return ioctlsocket(socket, FIONBIO, &nonBloquant) == 0;
#else
    const int drapeaux = fcntl(socket, F_GETFL, 0);
    return drapeaux >= 0 && fcntl(socket, F_SETFL, drapeaux | O_NONBLOCK) == 0;
#endif
}

void envoyerBalise(Socket socket, const std::string& identifiant) {
    sockaddr_in destination{};
    destination.sin_family = AF_INET;
    destination.sin_port = htons(portBalise);
    destination.sin_addr.s_addr = htonl(INADDR_BROADCAST);
    const std::string message = identifiant + " " + std::to_string(portJeu);
    sendto(socket, message.c_str(), static_cast<int>(message.size()), 0,
           reinterpret_cast<const sockaddr*>(&destination), sizeof(destination));
}
}  // namespace

int main() {
#ifdef _WIN32
    WSADATA donneesSocket{};
    if (WSAStartup(MAKEWORD(2, 2), &donneesSocket) != 0) {
        std::cerr << "Winsock initialization failed.\n";
        return 1;
    }
#endif

    std::string identifiant;
    std::cout << "Your identifier: " << std::flush;
    if (!(std::cin >> identifiant)) {
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    Socket reception = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    Socket emission = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (reception == socketInvalide || emission == socketInvalide) {
        std::cerr << "Could not create UDP sockets.\n";
        if (reception != socketInvalide) fermerSocket(reception);
        if (emission != socketInvalide) fermerSocket(emission);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    int autoriserDiffusion = 1;
    setsockopt(emission, SOL_SOCKET, SO_BROADCAST,
               reinterpret_cast<const char*>(&autoriserDiffusion), sizeof(autoriserDiffusion));

    sockaddr_in adresseLocale{};
    adresseLocale.sin_family = AF_INET;
    adresseLocale.sin_port = htons(portBalise);
    adresseLocale.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(reception, reinterpret_cast<const sockaddr*>(&adresseLocale), sizeof(adresseLocale)) < 0 ||
        !rendreNonBloquant(reception)) {
        std::cerr << "Could not open the non-blocking beacon socket.\n";
        fermerSocket(reception);
        fermerSocket(emission);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    std::map<std::string, HoteVisible> hotes;
    auto prochainEnvoi = std::chrono::steady_clock::now();
    std::cout << "Discovery active (beacons " << portBalise << ", game " << portJeu << ").\n"
              << "Enter an IPv4 address for manual connection, or q to quit.\n";

    bool termine = false;
    while (!termine) {
        const auto maintenant = std::chrono::steady_clock::now();
        if (maintenant >= prochainEnvoi) {
            envoyerBalise(emission, identifiant);
            prochainEnvoi = maintenant + intervalleBalise;
        }

        char tampon[256];
        sockaddr_in origine{};
#ifdef _WIN32
        int tailleOrigine = sizeof(origine);
#else
        socklen_t tailleOrigine = sizeof(origine);
#endif
        const int octetsRecus = recvfrom(reception, tampon, sizeof(tampon) - 1, 0,
                                         reinterpret_cast<sockaddr*>(&origine), &tailleOrigine);
        if (octetsRecus > 0) {
            tampon[octetsRecus] = '\0';
            char nomRecu[256]{};
            unsigned int portAnnonce = 0;
            if (std::sscanf(tampon, "%255s %u", nomRecu, &portAnnonce) == 2 &&
                std::string(nomRecu) != identifiant && portAnnonce == portJeu) {
                const std::string adresse = inet_ntoa(origine.sin_addr);
                const std::string cle = adresse + ":" + nomRecu;
                hotes[cle] = {nomRecu, maintenant};
            }
        }

        for (auto hote = hotes.begin(); hote != hotes.end();) {
            if (maintenant - hote->second.derniereBalise > delaiExpiration) {
                hote = hotes.erase(hote);
            } else {
                ++hote;
            }
        }

        std::cout << "\rVisible hosts: " << hotes.size() << "                         " << std::flush;
        if (std::cin.rdbuf()->in_avail() > 0) {
            std::string saisie;
            std::getline(std::cin >> std::ws, saisie);
            if (saisie == "q" || saisie == "Q") {
                termine = true;
            } else if (!saisie.empty()) {
                in_addr adresseManuelle{};
                if (inet_pton(AF_INET, saisie.c_str(), &adresseManuelle) == 1) {
                    std::cout << "\nManual connection to " << saisie << ':' << portJeu << '\n';
                } else {
                    std::cout << "\nInvalid IPv4 address.\n";
                }
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    std::cout << '\n';
    fermerSocket(reception);
    fermerSocket(emission);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
