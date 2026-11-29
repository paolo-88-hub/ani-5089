#include <iostream>
#include <memory>

enum class BackendType {
    Simulateur,
    CasqueOpenXR
};

struct DescripteurSession {
    BackendType backend = BackendType::Simulateur;
};

class Backend {
public:
    virtual ~Backend() = default;
    virtual bool initialiser() = 0;
    virtual const char* nom() const = 0;
};

class BackendSimulateur final : public Backend {
public:
    bool initialiser() override { return true; }
    const char* nom() const override { return "SIMULATEUR"; }
};

class BackendOpenXR final : public Backend {
public:
    bool initialiser() override {
        // Cette démonstration n'a pas de runtime OpenXR ni de casque connecté.
        return false;
    }
    const char* nom() const override { return "OPENXR"; }
};

std::unique_ptr<Backend> creerBackend(const DescripteurSession& desc) {
    std::unique_ptr<Backend> backend;

    // Seul endroit qui lit le champ de choix du backend.
    if (desc.backend == BackendType::CasqueOpenXR) {
        backend = std::make_unique<BackendOpenXR>();
    } else {
        backend = std::make_unique<BackendSimulateur>();
    }

    if (!backend->initialiser()) {
        std::cout << "OpenXR indisponible : repli sur le simulateur.\n";
        backend.reset();
        backend = std::make_unique<BackendSimulateur>();
        if (!backend->initialiser()) {
            return nullptr;
        }
    }

    return backend;
}

void dessinerSceneMetier() {
    // Même scène et même pose pour les deux sessions : sol, cube, sphère, piliers.
    std::cout << "Scene commune : pose fixe, sol, cube, sphere et quatre piliers.\n";
}

void lancerApplication(const DescripteurSession& desc) {
    std::unique_ptr<Backend> backend = creerBackend(desc);
    if (!backend) {
        std::cout << "Aucun backend disponible.\n";
        return;
    }

    std::cout << "Backend actif : " << backend->nom() << '\n';
    dessinerSceneMetier();
}

int main() {
    DescripteurSession desc;

    // Première exécution : simulateur.
    desc.backend = BackendType::Simulateur;
    lancerApplication(desc);

    // Deuxième exécution : seul ce champ change. OpenXR échoue ici faute de runtime;
    // la fabrique retombe sur le simulateur avant de dessiner la même scène.
    desc.backend = BackendType::CasqueOpenXR;
    lancerApplication(desc);
    return 0;
}
