#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKEvent/NkMouseEvent.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKMath/NkQuat.h"
#include "NKRHI/Core/NkDeviceFactory.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Core/NkCamera.h"
#include "NKRenderer/Core/NkRenderGraph.h"
#include "NKRenderer/Core/NkTextureLibrary.h"
#include "NKRenderer/Materials/NkMaterialCollection.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKRenderer/Tools/Offscreen/NkOffscreenTarget.h"
#include "NKRenderer/Tools/Render2D/NkRender2D.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace nkentseu;
using namespace nkentseu::renderer;

static void ConfigureAppData(NkAppData& data) {
    data.appName = "PoseMurTroisTemps";
}
NK_REGISTER_ENTRY_APPDATA_UPDATER(ConfigureAppData)

namespace {
struct Mur {
    float x1;
    float x2;
};

struct OutilPose {
    bool enCours = false;
    bool aimantationActive = true;
    float depart = 0.f;
    float courant = 0.f;
    std::vector<Mur> murs;

    static float Aimante(float valeur) {
        return std::round(valeur / 0.1f) * 0.1f;
    }

    void Appui(float viseX) {
        depart = aimantationActive ? Aimante(viseX) : viseX;
        courant = depart;
        enCours = true;
    }

    void Deplacer(float viseX) {
        if (enCours) {
            courant = aimantationActive ? Aimante(viseX) : viseX;
        }
    }

    void Relacher() {
        if (enCours) {
            murs.push_back({depart, courant});
            enCours = false;
        }
    }
};

void DessinerCube(NkRender3D* rendu, NkMeshHandle cube, const NkVec3f& centre,
                  const NkVec3f& taille, const NkVec3f& couleur) {
    NkDrawCall3D appel;
    appel.mesh = cube;
    appel.transform = NkMat4f::Translate(centre) * NkMat4f::Scale(taille);
    appel.aabb = {{centre.x - taille.x, centre.y - taille.y, centre.z - taille.z},
                  {centre.x + taille.x, centre.y + taille.y, centre.z + taille.z}};
    appel.tint = couleur;
    appel.metallic = 0.f;
    appel.roughness = 0.85f;
    rendu->Submit(appel);
}

void DessinerGrille(NkRender3D* rendu, NkMeshHandle cube) {
    for (int i = -10; i <= 10; ++i) {
        const float p = static_cast<float>(i) * 0.1f;
        DessinerCube(rendu, cube, {p, 0.035f, 0.f}, {0.014f, 0.014f, 2.f},
                     {0.28f, 0.43f, 0.48f});
        DessinerCube(rendu, cube, {0.f, 0.035f, p}, {2.f, 0.014f, 0.014f},
                     {0.28f, 0.43f, 0.48f});
    }
}

uint64 LireEntierEnvironnement(const char* nom, uint64 valeurParDefaut) {
    const char* valeur = std::getenv(nom);
    return valeur == nullptr ? valeurParDefaut : std::strtoull(valeur, nullptr, 10);
}
}  // namespace

int nkmain(const NkEntryState&) {
    NkWindowConfig configFenetre;
    configFenetre.title = "Poser un mur en trois temps";
    configFenetre.width = 1280;
    configFenetre.height = 720;
    configFenetre.centered = true;
    NkWindow fenetre(configFenetre);
    if (!fenetre.IsValid()) return 1;

    NkDeviceInitInfo infoAppareil{};
    infoAppareil.surface = fenetre.GetSurfaceDesc();
    infoAppareil.width = fenetre.GetSize().x;
    infoAppareil.height = fenetre.GetSize().y;
    NkIDevice* appareil = NkDeviceFactory::CreateAutoDetect(infoAppareil);
    if (appareil == nullptr) return 1;

    NkRendererConfig configEcran = NkRendererConfig::For2D(
        infoAppareil.api, infoAppareil.width, infoAppareil.height);
    NkRenderer* renduEcran = NkRenderer::Create(appareil, configEcran);
    if (renduEcran == nullptr || !renduEcran->Initialize()) {
        NkRenderer::Destroy(renduEcran);
        NkDeviceFactory::Destroy(appareil);
        return 1;
    }

    NkOffscreenDesc descCapture;
    descCapture.width = infoAppareil.width;
    descCapture.height = infoAppareil.height;
    descCapture.hasDepth = true;
    descCapture.hdr = false;
    descCapture.colorFmt = NkGPUFormat::NK_RGBA8_UNORM;
    descCapture.readable = true;
    descCapture.readback = true;
    descCapture.name = "PoseMur";
    NkOffscreenTarget* capture = renduEcran->CreateOffscreen(descCapture);
    if (capture == nullptr) {
        NkRenderer::Destroy(renduEcran);
        NkDeviceFactory::Destroy(appareil);
        return 1;
    }

    NkRendererConfig configScene = NkRendererConfig::ForGame(
        infoAppareil.api, infoAppareil.width, infoAppareil.height);
    configScene.Disable(NK_SS_RENDER2D);
    configScene.Disable(NK_SS_TEXT);
    configScene.Disable(NK_SS_OVERLAY);
    configScene.Enable(NK_SS_OFFSCREEN);
    NkRenderer* rendu = NkRenderer::Create(appareil, configScene);
    if (rendu == nullptr || !rendu->Initialize()) {
        NkRenderer::Destroy(rendu);
        NkRenderer::Destroy(renduEcran);
        NkDeviceFactory::Destroy(appareil);
        return 1;
    }
    rendu->SetFinalColorTarget(
        renduEcran->GetTextures()->GetRHIHandle(capture->GetColorResult()));

    NkMeshHandle cube = rendu->GetMeshSystem()->GetCube();
    NkEventSystem& evenements = NkEvents();
    bool enVie = true;
    evenements.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent*) { enVie = false; });
    OutilPose outil;
    bool boutonTenu = false;
    bool aimantationForceeDesactivee = false;
    float viseX = 0.f;
    evenements.AddEventCallback<NkMouseButtonPressEvent>([&](NkMouseButtonPressEvent* e) {
        if (e->GetButton() == NkMouseButton::NK_MB_LEFT && !boutonTenu) {
            boutonTenu = true;
            viseX = static_cast<float>(e->GetX() - 640) / 240.f;
            outil.aimantationActive = !aimantationForceeDesactivee && !NkInput.IsShiftDown();
            outil.Appui(viseX);
        }
    });
    evenements.AddEventCallback<NkMouseButtonPressEvent>([&](NkMouseButtonPressEvent* e) {
        if (e->GetButton() == NkMouseButton::NK_MB_RIGHT) {
            aimantationForceeDesactivee = true;
            outil.aimantationActive = false;
        }
    });
    evenements.AddEventCallback<NkMouseMoveEvent>([&](NkMouseMoveEvent* e) {
        viseX = static_cast<float>(e->GetX() - 640) / 240.f;
        if (boutonTenu) {
            outil.aimantationActive = !aimantationForceeDesactivee && !e->GetModifiers().shift;
            outil.Deplacer(viseX);
        }
    });
    evenements.AddEventCallback<NkMouseButtonReleaseEvent>([&](NkMouseButtonReleaseEvent* e) {
        if (e->GetButton() == NkMouseButton::NK_MB_LEFT && boutonTenu) {
            viseX = static_cast<float>(e->GetX() - 640) / 240.f;
            outil.aimantationActive = !aimantationForceeDesactivee && !e->GetModifiers().shift;
            outil.Deplacer(viseX);
            outil.Relacher();
            boutonTenu = false;
        }
    });
    evenements.AddEventCallback<NkMouseButtonReleaseEvent>([&](NkMouseButtonReleaseEvent* e) {
        if (e->GetButton() == NkMouseButton::NK_MB_RIGHT) {
            aimantationForceeDesactivee = false;
            outil.aimantationActive = true;
        }
    });

    const uint64 imageCapture = LireEntierEnvironnement("MUR_SHOT", 0);
    const char* cheminCapture = std::getenv("MUR_SHOT_PATH");
    if (cheminCapture == nullptr) cheminCapture = "apercu.png";
    uint64 image = 0;

    while (enVie && fenetre.IsOpen()) {
        evenements.PollEvents();

        // Le mode demo permet de produire des captures reproductibles : le
        // fantome est visible pendant le geste, puis le relachement cree le mur.
        if (imageCapture == 1 && image == 0) {
            outil.Appui(-0.8f);
            outil.Deplacer(0.8f);
            boutonTenu = true;
        } else if (imageCapture == 2 && image == 0) {
            outil.Appui(-0.8f);
            outil.Deplacer(0.8f);
            outil.Relacher();
            boutonTenu = false;
        }

        if (!renduEcran->BeginFrame()) continue;
        NkICommandBuffer* commande = renduEcran->GetCmd();
        NkRender3D* rendu3d = rendu->GetRender3D();
        rendu->FlushGraphRebuilds();
        rendu3d->ResetFrame();
        if (auto* materiaux = rendu->GetMaterialCollection()) materiaux->Upload();

        NkCamera3DData camera;
        camera.position = {0.f, 2.2f, 3.8f};
        camera.target = {0.f, 0.55f, 0.f};
        camera.up = {0.f, 1.f, 0.f};
        camera.fovY = 55.f;
        camera.aspect = static_cast<float32>(infoAppareil.width) /
                        static_cast<float32>(infoAppareil.height);
        camera.nearPlane = 0.05f;
        camera.farPlane = 100.f;
        NkSceneContext scene;
        scene.camera = NkCamera3D(camera);
        NkLightDesc lumiere;
        lumiere.type = NkLightType::NK_DIRECTIONAL;
        lumiere.direction = {-0.4f, -1.f, -0.3f};
        lumiere.color = {1.f, 0.95f, 0.88f};
        lumiere.intensity = 3.f;
        lumiere.castShadow = false;
        scene.lights.PushBack(lumiere);
        rendu3d->BeginScene(scene);

        DessinerCube(rendu3d, cube, {0.f, -0.08f, 0.f}, {2.4f, 0.16f, 2.4f},
                     {0.16f, 0.20f, 0.24f});
        if (outil.enCours) DessinerGrille(rendu3d, cube);
        for (const Mur& mur : outil.murs) {
            const float milieu = (mur.x1 + mur.x2) * 0.5f;
        const float longueur = std::max(0.12f, std::abs(mur.x2 - mur.x1));
        DessinerCube(rendu3d, cube, {milieu, 0.62f, -0.15f},
                     {longueur, 1.24f, 0.18f}, {0.83f, 0.48f, 0.24f});
        }
        if (outil.enCours) {
            const float milieu = (outil.depart + outil.courant) * 0.5f;
            const float longueur = std::max(0.12f, std::abs(outil.courant - outil.depart));
            DessinerCube(rendu3d, cube, {milieu, 0.62f, -0.15f},
                         {longueur, 1.24f, 0.16f}, {0.25f, 0.82f, 0.95f});
        }

        if (auto* graphe = rendu->GetRenderGraph()) graphe->Execute(commande);
        if (auto* rendu2d = renduEcran->GetRender2D()) {
            rendu2d->DrawImage(capture->GetColorResult(),
                {0.f, 0.f, static_cast<float32>(infoAppareil.width),
                 static_cast<float32>(infoAppareil.height)});
        }
        renduEcran->Present();
        renduEcran->EndFrame();
        ++image;

        if (imageCapture != 0 && image == imageCapture) {
            const bool captureReussie = capture->Capture(cheminCapture);
            std::fprintf(stderr, "Capture %s : %s\n", cheminCapture,
                         captureReussie ? "OK" : "ECHEC");
            enVie = false;
        }
    }

    appareil->WaitIdle();
    NkRenderer::Destroy(rendu);
    NkRenderer::Destroy(renduEcran);
    NkDeviceFactory::Destroy(appareil);
    fenetre.Close();
    return 0;
}
