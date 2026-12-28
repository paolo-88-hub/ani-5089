#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkWindowEvent.h"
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

#include <cstdio>
#include <cstdlib>

using namespace nkentseu;
using namespace nkentseu::renderer;

static void ConfigureAppData(NkAppData& data) {
    data.appName = "ParticipantsDistants";
}
NK_REGISTER_ENTRY_APPDATA_UPDATER(ConfigureAppData)

namespace {
struct Participant {
    const char* nom;
    NkVec3f positionTete;
    NkQuatf orientationTete;
    NkVec3f mainGauche;
    NkQuatf orientationMainGauche;
    NkVec3f mainDroite;
    NkQuatf orientationMainDroite;
    NkVec3f couleur;
};

void DessinerCube(NkRender3D* rendu, NkMeshHandle cube, const NkVec3f& centre,
                  const NkVec3f& taille, const NkQuatf& orientation,
                  const NkVec3f& couleur) {
    NkDrawCall3D appel;
    appel.mesh = cube;
    appel.transform = NkMat4f::Translate(centre) * orientation.ToMat4() *
                      NkMat4f::Scale(taille);
    appel.aabb = {{centre.x - taille.x, centre.y - taille.y, centre.z - taille.z},
                  {centre.x + taille.x, centre.y + taille.y, centre.z + taille.z}};
    appel.tint = couleur;
    appel.metallic = 0.f;
    appel.roughness = 0.8f;
    rendu->Submit(appel);
}

void DessinerParticipant(NkRender3D* rendu, NkMeshHandle cube, const Participant& participant) {
    DessinerCube(rendu, cube, participant.positionTete, {0.30f, 0.22f, 0.24f},
                 participant.orientationTete, participant.couleur);

    const NkVec3f directionAvant = participant.orientationTete * NkVec3f(0.f, 0.f, 1.f);
    const NkVec3f centreRepere = participant.positionTete + directionAvant * 0.13f;
    DessinerCube(rendu, cube, centreRepere, {0.16f, 0.10f, 0.035f},
                 participant.orientationTete, {1.f, 0.95f, 0.25f});

    DessinerCube(rendu, cube, participant.mainGauche, {0.10f, 0.24f, 0.10f},
                 participant.orientationMainGauche, participant.couleur);
    DessinerCube(rendu, cube, participant.mainDroite, {0.10f, 0.24f, 0.10f},
                 participant.orientationMainDroite, participant.couleur);
}

void SoumettreSalle(NkRender3D* rendu, NkMeshHandle cube) {
    const NkVec3f solCentre(0.f, -0.10f, 0.f);
    const NkVec3f solTaille(5.f, 0.20f, 5.f);
    NkDrawCall3D sol;
    sol.mesh = cube;
    sol.transform = NkMat4f::Translate(solCentre) * NkMat4f::Scale(solTaille);
    sol.aabb = {{-2.5f, -0.2f, -2.5f}, {2.5f, 0.f, 2.5f}};
    sol.tint = {0.22f, 0.25f, 0.30f};
    sol.roughness = 1.f;
    rendu->Submit(sol);

}

uint64 LireEntierEnvironnement(const char* nom, uint64 valeurParDefaut) {
    const char* valeur = std::getenv(nom);
    return valeur == nullptr ? valeurParDefaut : std::strtoull(valeur, nullptr, 10);
}
}  // namespace

int nkmain(const NkEntryState&) {
    const char* identifiantLocal = std::getenv("PARTICIPANT_ID");
    if (identifiantLocal == nullptr) {
        identifiantLocal = "ada";
    }

    NkWindowConfig configurationFenetre;
    configurationFenetre.title = "Trois cubes et une couleur";
    configurationFenetre.width = 1280;
    configurationFenetre.height = 720;
    configurationFenetre.centered = true;

    NkWindow fenetre(configurationFenetre);
    if (!fenetre.IsValid()) {
        std::fprintf(stderr, "Impossible de creer la fenetre.\n");
        return 1;
    }

    NkDeviceInitInfo informationsAppareil{};
    informationsAppareil.surface = fenetre.GetSurfaceDesc();
    informationsAppareil.width = fenetre.GetSize().x;
    informationsAppareil.height = fenetre.GetSize().y;
    NkIDevice* appareil = NkDeviceFactory::CreateAutoDetect(informationsAppareil);
    if (appareil == nullptr) {
        std::fprintf(stderr, "Aucun appareil graphique disponible.\n");
        return 1;
    }

    NkRendererConfig configurationEcran =
        NkRendererConfig::For2D(informationsAppareil.api, informationsAppareil.width,
                                informationsAppareil.height);
    NkRenderer* renduEcran = NkRenderer::Create(appareil, configurationEcran);
    if (renduEcran == nullptr || !renduEcran->Initialize()) {
        NkRenderer::Destroy(renduEcran);
        NkDeviceFactory::Destroy(appareil);
        return 1;
    }

    NkOffscreenDesc descriptionCapture;
    descriptionCapture.width = informationsAppareil.width;
    descriptionCapture.height = informationsAppareil.height;
    descriptionCapture.hasDepth = true;
    descriptionCapture.hdr = false;
    descriptionCapture.colorFmt = NkGPUFormat::NK_RGBA8_UNORM;
    descriptionCapture.readable = true;
    descriptionCapture.readback = true;
    descriptionCapture.name = "VueParticipants";
    NkOffscreenTarget* cibleCapture = renduEcran->CreateOffscreen(descriptionCapture);
    if (cibleCapture == nullptr) {
        NkRenderer::Destroy(renduEcran);
        NkDeviceFactory::Destroy(appareil);
        return 1;
    }

    NkRendererConfig configurationScene =
        NkRendererConfig::ForGame(informationsAppareil.api, informationsAppareil.width,
                                  informationsAppareil.height);
    configurationScene.Disable(NK_SS_RENDER2D);
    configurationScene.Disable(NK_SS_TEXT);
    configurationScene.Disable(NK_SS_OVERLAY);
    configurationScene.Enable(NK_SS_OFFSCREEN);
    NkRenderer* rendu = NkRenderer::Create(appareil, configurationScene);
    if (rendu == nullptr || !rendu->Initialize()) {
        NkRenderer::Destroy(rendu);
        NkRenderer::Destroy(renduEcran);
        NkDeviceFactory::Destroy(appareil);
        return 1;
    }
    rendu->SetFinalColorTarget(
        renduEcran->GetTextures()->GetRHIHandle(cibleCapture->GetColorResult()));

    NkMeshHandle cube = rendu->GetMeshSystem()->GetCube();
    const NkQuatf orientationAda = NkQuatf::Identity();
    const Participant ada{"ada", {-0.8f, 1.7f, 0.f}, orientationAda,
                          {-1.05f, 1.25f, 0.f}, NkQuatf::Identity(),
                          {-0.55f, 1.25f, 0.f}, NkQuatf::Identity(), {0.20f, 0.65f, 0.95f}};
    const Participant bilal{"bilal", {0.65f, 1.7f, -0.8f}, NkQuatf::RotateY(NkAngle(25.f)),
                            {0.35f, 1.2f, -0.7f}, NkQuatf::RotateZ(NkAngle(12.f)),
                            {0.95f, 1.25f, -0.9f}, NkQuatf::RotateZ(NkAngle(-10.f)),
                            {0.95f, 0.35f, 0.20f}};

    NkEventSystem& evenements = NkEvents();
    bool enCours = true;
    evenements.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent*) { enCours = false; });
    evenements.AddEventCallback<NkKeyPressEvent>([&](NkKeyPressEvent* evenement) {
        if (evenement->GetKey() == NkKey::NK_ESCAPE) enCours = false;
    });

    const uint64 imageCapture = LireEntierEnvironnement("PARTICIPANT_SHOT", 0);
    const char* cheminCapture = std::getenv("PARTICIPANT_SHOT_PATH");
    if (cheminCapture == nullptr) cheminCapture = "vue-a.png";
    uint64 image = 0;

    while (enCours && fenetre.IsOpen()) {
        evenements.PollEvents();
        if (!enCours || !renduEcran->BeginFrame()) continue;
        NkICommandBuffer* commande = renduEcran->GetCmd();

        NkRender3D* rendu3d = rendu->GetRender3D();
        rendu->FlushGraphRebuilds();
        rendu3d->ResetFrame();
        if (auto* materiaux = rendu->GetMaterialCollection()) {
            materiaux->Upload();
        }
        NkCamera3DData donneesCamera;
        donneesCamera.position = {0.f, 2.4f, 4.8f};
        donneesCamera.target = {0.f, 1.1f, -0.2f};
        donneesCamera.up = {0.f, 1.f, 0.f};
        donneesCamera.fovY = 60.f;
        donneesCamera.aspect = static_cast<float32>(informationsAppareil.width) /
                               static_cast<float32>(informationsAppareil.height);
        donneesCamera.nearPlane = 0.05f;
        donneesCamera.farPlane = 100.f;

        NkSceneContext scene;
        scene.camera = NkCamera3D(donneesCamera);
        NkLightDesc lumiere;
        lumiere.type = NkLightType::NK_DIRECTIONAL;
        lumiere.direction = {-0.4f, -1.f, -0.3f};
        lumiere.color = {1.f, 0.95f, 0.88f};
        lumiere.intensity = 3.f;
        lumiere.castShadow = false;
        scene.lights.PushBack(lumiere);
        rendu3d->BeginScene(scene);
        SoumettreSalle(rendu3d, cube);

        const Participant* participantsDistants[] = {&ada, &bilal};
        for (const Participant* participant : participantsDistants) {
            if (participant->nom != std::string(identifiantLocal)) {
                DessinerParticipant(rendu3d, cube, *participant);
            }
        }

        if (auto* graphe = rendu->GetRenderGraph()) {
            graphe->Execute(commande);
        }
        if (auto* rendu2d = renduEcran->GetRender2D()) {
            rendu2d->DrawImage(cibleCapture->GetColorResult(),
                               {0.f, 0.f, static_cast<float32>(informationsAppareil.width),
                                static_cast<float32>(informationsAppareil.height)});
        }
        renduEcran->Present();
        renduEcran->EndFrame();
        ++image;

        if (imageCapture != 0 && image == imageCapture) {
            cibleCapture->Capture(cheminCapture);
        }
    }

    appareil->WaitIdle();
    NkRenderer::Destroy(rendu);
    NkRenderer::Destroy(renduEcran);
    NkDeviceFactory::Destroy(appareil);
    fenetre.Close();
    return 0;
}

