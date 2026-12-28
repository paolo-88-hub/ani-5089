#include <chrono>
#include <cstdio>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <sstream>
#include <thread>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <conio.h>
using Socket = SOCKET;
using LongueurAdresse = int;
constexpr Socket socketInvalide = INVALID_SOCKET;
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
using Socket = int;
using LongueurAdresse = socklen_t;
constexpr Socket socketInvalide = -1;
#endif

namespace {
constexpr unsigned short portBalise = 7778;
constexpr unsigned short portJeu = 7777;
constexpr auto intervalleBalise = std::chrono::seconds(1);
constexpr auto delaiExpiration = std::chrono::seconds(5);

struct HoteVisible {
    std::string nom;
    std::string adresse;
    unsigned short port;
    std::chrono::steady_clock::time_point derniereBalise;
    bool ajoutManuel;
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

bool lireCaractereDisponible(char& caractere) {
#ifdef _WIN32
    if (!_kbhit()) return false;
    caractere = static_cast<char>(_getch());
    return true;
#else
    fd_set lecture;
    FD_ZERO(&lecture);
    FD_SET(STDIN_FILENO, &lecture);
    timeval attente{};
    if (select(STDIN_FILENO + 1, &lecture, nullptr, nullptr, &attente) <= 0) return false;
    return read(STDIN_FILENO, &caractere, 1) == 1;
#endif
}

std::string adresseTexte(const sockaddr_in& adresse) {
    char tampon[INET_ADDRSTRLEN]{};
    if (inet_ntop(AF_INET, &adresse.sin_addr, tampon, sizeof(tampon)) == nullptr) return {};
    return tampon;
}

void afficherListe(const std::map<std::string, HoteVisible>& hotes,
                   std::chrono::steady_clock::time_point maintenant) {
    std::cout << "\nHotes visibles : " << hotes.size() << '\n';
    for (const auto& entree : hotes) {
        const HoteVisible& hote = entree.second;
        const auto age = std::chrono::duration_cast<std::chrono::milliseconds>(
            maintenant - hote.derniereBalise).count();
        std::cout << "hote : " << hote.nom << " (" << hote.adresse << ")"
                  << ", port : " << hote.port << ", age : " << age << " ms";
        if (hote.ajoutManuel) std::cout << " (saisie manuelle)";
        std::cout << '\n';
    }
    std::cout << "Commande : adresse IPv4 pour secours, q pour quitter > " << std::flush;
}
}  // namespace

int main() {
#ifdef _WIN32
    WSADATA donneesSocket{};
    if (WSAStartup(MAKEWORD(2, 2), &donneesSocket) != 0) {
        std::cerr << "Initialisation de Winsock impossible.\n";
        return 1;
    }
#endif

    std::string identifiant;
    std::cout << "Identifiant de cette machine : " << std::flush;
    if (!(std::cin >> identifiant)) {
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    Socket reception = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    Socket emission = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (reception == socketInvalide || emission == socketInvalide) {
        std::cerr << "Creation des sockets UDP impossible.\n";
        if (reception != socketInvalide) fermerSocket(reception);
        if (emission != socketInvalide) fermerSocket(emission);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    int reutiliserAdresse = 1;
    setsockopt(reception, SOL_SOCKET, SO_REUSEADDR,
               reinterpret_cast<const char*>(&reutiliserAdresse), sizeof(reutiliserAdresse));
    int autoriserDiffusion = 1;
    setsockopt(emission, SOL_SOCKET, SO_BROADCAST,
               reinterpret_cast<const char*>(&autoriserDiffusion), sizeof(autoriserDiffusion));

    sockaddr_in adresseLocale{};
    adresseLocale.sin_family = AF_INET;
    adresseLocale.sin_port = htons(portBalise);
    adresseLocale.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(reception, reinterpret_cast<const sockaddr*>(&adresseLocale), sizeof(adresseLocale)) < 0 ||
        !rendreNonBloquant(reception)) {
        std::cerr << "Ouverture non bloquante du port de balise impossible.\n";
        fermerSocket(reception);
        fermerSocket(emission);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    std::map<std::string, HoteVisible> hotesParAdresse;
    std::string saisie;
    auto prochainEnvoi = std::chrono::steady_clock::now();
    auto prochaineAffichage = prochainEnvoi;
    bool termine = false;
    std::cout << "Balises UDP : port " << portBalise << " (une par seconde). "
              << "Port de jeu annonce : " << portJeu << ".\n";
    afficherListe(hotesParAdresse, std::chrono::steady_clock::now());

    while (!termine) {
        const auto maintenant = std::chrono::steady_clock::now();
        if (maintenant >= prochainEnvoi) {
            envoyerBalise(emission, identifiant);
            prochainEnvoi = maintenant + intervalleBalise;
        }

        char tampon[256]{};
        sockaddr_in origine{};
        LongueurAdresse tailleOrigine = sizeof(origine);
        const int octetsRecus = recvfrom(reception, tampon, sizeof(tampon) - 1, 0,
                                         reinterpret_cast<sockaddr*>(&origine), &tailleOrigine);
        if (octetsRecus > 0) {
            char nomRecu[256]{};
            unsigned int portAnnonce = 0;
            if (std::sscanf(tampon, "%255s %u", nomRecu, &portAnnonce) == 2 &&
                std::string(nomRecu) != identifiant && portAnnonce == portJeu) {
                const std::string adresse = adresseTexte(origine);
                if (!adresse.empty()) {
                    hotesParAdresse[adresse] = {nomRecu, adresse,
                        static_cast<unsigned short>(portAnnonce), maintenant, false};
                }
            }
        }

        for (auto hote = hotesParAdresse.begin(); hote != hotesParAdresse.end();) {
            if (!hote->second.ajoutManuel &&
                maintenant - hote->second.derniereBalise > delaiExpiration) {
                hote = hotesParAdresse.erase(hote);
            } else {
                ++hote;
            }
        }

        char caractere = '\0';
        while (lireCaractereDisponible(caractere)) {
            if (caractere == '\r' || caractere == '\n') {
                if (saisie == "q" || saisie == "Q") {
                    termine = true;
                    break;
                }
                if (!saisie.empty()) {
                    sockaddr_in destination{};
                    destination.sin_family = AF_INET;
                    destination.sin_port = htons(portJeu);
                    if (inet_pton(AF_INET, saisie.c_str(), &destination.sin_addr) == 1) {
                        Socket socketManuel = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
                        if (socketManuel != socketInvalide &&
                            connect(socketManuel, reinterpret_cast<const sockaddr*>(&destination),
                                    sizeof(destination)) == 0) {
                            const std::string message = "CONNECT " + identifiant;
                            send(socketManuel, message.c_str(), static_cast<int>(message.size()), 0);
                            hotesParAdresse[saisie] = {"connexion-manuelle", saisie, portJeu,
                                                       maintenant, true};
                            std::cout << "\nCible manuelle selectionnee : " << saisie
                                      << ':' << portJeu << " (requete UDP envoyee).\n";
                        } else {
                            std::cout << "\nConnexion UDP impossible vers " << saisie
                                      << ':' << portJeu << ".\n";
                        }
                        if (socketManuel != socketInvalide) fermerSocket(socketManuel);
                    } else {
                        std::cout << "\nAdresse IPv4 invalide.\n";
                    }
                }
                saisie.clear();
                prochaineAffichage = maintenant;
                break;
            }
            if (caractere == '\b' || caractere == 127) {
                if (!saisie.empty()) {
                    saisie.pop_back();
#ifdef _WIN32
                    std::cout << "\b \b" << std::flush;
#endif
                }
            } else if (caractere >= 32 && caractere <= 126) {
                saisie.push_back(caractere);
#ifdef _WIN32
                std::cout << caractere << std::flush;
#endif
            }
        }

        if (maintenant >= prochaineAffichage) {
            afficherListe(hotesParAdresse, maintenant);
            prochaineAffichage = maintenant + std::chrono::seconds(1);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    std::cout << "\nArret de la decouverte.\n";
    fermerSocket(reception);
    fermerSocket(emission);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
