// =============================================================================
//  Étape 5 — la salle, en cubes, aux dimensions du chapitre 2.
//
//  Pas encore de casque, pas encore de tête : une caméra fixe, posée à hauteur
//  d'yeux, qui regarde la porte. C'est le décor sur lequel tout le reste du
//  livre se jugera, et c'est pour cela qu'il est bâti maintenant.
//
//  Toutes les dimensions sont en MÈTRES, et viennent du tableau du chapitre 7 :
//      sol 4 x 4, murs 2,5 de haut, porte 0,9 x 2,0,
//      deux fenêtres 1,2 x 1,0, table 1,2 x 0,8 avec le plateau à 0,75.
//
//  Le cube et la sphère de NkMeshSystem sont UNITAIRES, de demi-étendue 0,5 :
//  une échelle S donne donc une taille S, et poser un objet au sol demande de
//  le translater de S/2. Le plan de GetPlane() est unitaire LUI AUSSI, de
//  demi-étendue 0,5 : une échelle S y donne un côté S, et non un demi-côté.
//  Se tromper là-dessus donne un sol deux fois trop petit, qui flotte au
//  milieu de la pièce, et rien ne le signale.
// =============================================================================
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#define NK_RHI_VK_ENABLED
#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKEvent/NkMouseEvent.h"
#include "NKMath/NkAngle.h"
#include "NKMath/NkQuat.h"
#include "NKTime/NkChrono.h"

#include "NKRHI/Core/NkDeviceFactory.h"
#include "NKRHI/Vulkan/NkVulkanCommandBuffer.h"
#include "NKRHI/Vulkan/NkVulkanDevice.h"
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
#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <windows.h>
#include <vector>

using namespace nkentseu;
using namespace nkentseu::renderer;

static void ConfigureAppData(NkAppData &d) { d.appName = "MaSalle"; }
NK_REGISTER_ENTRY_APPDATA_UPDATER(ConfigureAppData)

namespace {

	// ── Les dimensions de la salle, en un seul endroit ────────────────────
	// Elles sont ici, nommées, et pas semées dans le code : au chapitre 21 on
	// les lira depuis un fichier, et ce sont ces noms-là qui deviendront des
	// champs.
	const float32 kPiece = 4.00f;	  // côté intérieur du sol
	const float32 kPlafond = 2.50f;	  // hauteur sous plafond
	const float32 kMur = 0.10f;		  // épaisseur d'un mur
	const float32 kPorteL = 0.90f;	  // porte : largeur
	const float32 kPorteH = 2.00f;	  //         hauteur
	const float32 kFenL = 1.20f;	  // fenêtre : largeur
	const float32 kFenH = 1.00f;	  //           hauteur
	const float32 kFenY = 1.40f;	  //           hauteur de son centre
	const float32 kTableL = 1.20f;	  // table : longueur
	const float32 kTableP = 0.80f;	  //         profondeur
	const float32 kTableH = 0.75f;	  //         hauteur du plateau
	const float32 kYeux = 1.70f;	  // hauteur des yeux, debout

	const float32 kDemi = kPiece * 0.5f;

	// Un pavé posé dans la salle. `centre` est le centre géométrique, `taille`
	// les trois dimensions en mètres : on ne manipule jamais autre chose.
	void Pave(NkRender3D *r3d, NkMeshSystem *meshes, const NkVec3f &centre,
			  const NkVec3f &taille, const NkVec3f &teinte, float32 rugosite = 1.f) {
		NkDrawCall3D dc;
		dc.mesh = meshes->GetCube();
		dc.transform = NkMat4f::Translate(centre) * NkMat4f::Scale(taille);
		dc.aabb = { { centre.x - taille.x * 0.5f, centre.y - taille.y * 0.5f,
					  centre.z - taille.z * 0.5f },
					{ centre.x + taille.x * 0.5f, centre.y + taille.y * 0.5f,
					  centre.z + taille.z * 0.5f } };
		dc.tint = teinte;
		dc.metallic = 0.f;
		dc.roughness = rugosite;
		r3d->Submit(dc);
	}

	void SoumettreLaSalle(NkRender3D *r3d, NkMeshSystem *meshes) {
		const NkVec3f grisMur = { 0.72f, 0.70f, 0.66f };
		const NkVec3f grisSol = { 0.38f, 0.36f, 0.34f };
		const NkVec3f bois = { 0.55f, 0.38f, 0.22f };
		const NkVec3f vitre = { 0.75f, 0.85f, 0.92f };

		{ // le sol : le plan est unitaire, une échelle S donne un côté S
			NkDrawCall3D dc;
			dc.mesh = meshes->GetPlane();
			dc.transform = NkMat4f::Scale({ kPiece, 1.f, kPiece });
			dc.aabb = { { -kDemi, 0.f, -kDemi }, { kDemi, 0.f, kDemi } };
			dc.castShadow = false;
			dc.tint = grisSol;
			dc.metallic = 0.f;
			dc.roughness = 1.f;
			r3d->Submit(dc);
		}

		const float32 yMur = kPlafond * 0.5f;
		const float32 bord = kDemi + kMur * 0.5f;

		// Quatre murs. La porte est dans celui du fond, les fenêtres à gauche.
		Pave(r3d, meshes, { 0.f, yMur, -bord }, { kPiece, kPlafond, kMur }, grisMur);
		Pave(r3d, meshes, { 0.f, yMur, bord }, { kPiece, kPlafond, kMur }, grisMur);
		Pave(r3d, meshes, { -bord, yMur, 0.f }, { kMur, kPlafond, kPiece }, grisMur);
		Pave(r3d, meshes, { bord, yMur, 0.f }, { kMur, kPlafond, kPiece }, grisMur);

		// Le plafond. On l'oublie toujours, et le trou ne se voit qu'en levant
		// les yeux, c'est-à-dire le jour de la démonstration.
		Pave(r3d, meshes, { 0.f, kPlafond + kMur * 0.5f, 0.f },
			 { kPiece, kMur, kPiece }, grisMur);

		// La porte, fermée jusqu'au chapitre 17 : un panneau plaqué contre le
		// mur du fond, décalé pour ne pas se battre avec lui en profondeur.
		Pave(r3d, meshes, { -0.70f, kPorteH * 0.5f, -kDemi + 0.02f },
			 { kPorteL, kPorteH, 0.04f }, bois, 0.6f);

		// Deux fenêtres sur le mur de gauche, pour qu'il y ait un dehors.
		Pave(r3d, meshes, { -kDemi + 0.02f, kFenY, -0.90f },
			 { 0.04f, kFenH, kFenL }, vitre, 0.15f);
		Pave(r3d, meshes, { -kDemi + 0.02f, kFenY, 0.90f },
			 { 0.04f, kFenH, kFenL }, vitre, 0.15f);

		// La table : un plateau et quatre pieds. Le chapitre 12 y posera un
		// objet, le 21 la déplacera.
		const float32 tx = 0.60f, tz = 0.70f;
		const float32 ep = 0.05f;
		Pave(r3d, meshes, { tx, kTableH - ep * 0.5f, tz },
			 { kTableL, ep, kTableP }, bois, 0.5f);

		const float32 pied = 0.06f;
		const float32 hp = kTableH - ep;
		for (int i = 0; i < 4; ++i) {
			const float32 dx = ((i & 1) ? 1.f : -1.f) * (kTableL * 0.5f - pied);
			const float32 dz = ((i & 2) ? 1.f : -1.f) * (kTableP * 0.5f - pied);
			Pave(r3d, meshes, { tx + dx, hp * 0.5f, tz + dz },
				 { pied, hp, pied }, bois, 0.6f);
		}

		// Le repère d'un mètre du chapitre 9 : un cube d'un mètre de côté,
		// posé au sol, contre lequel on juge l'échelle de tout le reste.
		Pave(r3d, meshes, { -1.10f, 0.50f, 1.20f }, { 1.f, 1.f, 1.f },
			 { 0.85f, 0.80f, 0.30f }, 0.8f);
	}

	uint64 EnvU64(const char *nom, uint64 defaut) {
		const char *t = getenv(nom);
		if (t == nullptr || *t == '\0') return defaut;
		return (uint64)strtoull(t, nullptr, 10);
	}

	NkVec3f VitesseAngulaire(const NkQuatf &from, const NkQuatf &to, float32 dtSeconds) {
		if (dtSeconds <= 0.f) {
			return NkVec3f(0.f, 0.f, 0.f);
		}
		NkQuatf delta = (to * from.Conjugate()).Normalized();
		if (delta.w < 0.f) {
			delta = NkQuatf(-delta.x, -delta.y, -delta.z, -delta.w);
		}
		const float32 angleRad = delta.Angle().Rad();
		if (angleRad <= 1e-6f) {
			return NkVec3f(0.f, 0.f, 0.f);
		}
		return delta.Axis() * (angleRad / dtSeconds);
	}

	NkQuatf Extrapoler(const NkQuatf &orientation, const NkVec3f &vitesse, float32 dtSeconds) {
		const float32 speedRad = vitesse.Len();
		if (speedRad > 1e-6f) {
			const NkVec3f axis = vitesse * (1.f / speedRad);
			const NkQuatf delta(NkAngle::FromRad(speedRad * dtSeconds), axis);
			return (delta * orientation).Normalized();
		}
		return orientation;
	}

	float32 ErreurAngulaireDeg(const NkQuatf &a, const NkQuatf &b) {
		const NkQuatf delta = (b * a.Conjugate()).Normalized();
		return delta.Angle().Deg();
	}

} // namespace

int nkmain(const NkEntryState &state) {
	(void)state;

	const float64 lancementNs = (float64)NkChrono::Now().nanoseconds;
	const uint64 echelleMesure = EnvU64("MASALLE_SCALE", 1000);
	NkWindowConfig cfg;
	cfg.title = "Ma salle";
	cfg.width = static_cast<uint32>(1280 * echelleMesure / 1000);
	cfg.height = static_cast<uint32>(720 * echelleMesure / 1000);
	cfg.centered = true;
	cfg.vsync = true;

	NkWindow fenetre(cfg);
	if (!fenetre.IsValid()) {
		std::printf("[MaSalle] la fenetre n'a pas pu s'ouvrir\n");
		return 1;
	}

	NkDeviceInitInfo devInit{};
	devInit.surface = fenetre.GetSurfaceDesc();
	devInit.width = fenetre.GetSize().x;
	devInit.height = fenetre.GetSize().y;
	const uint32 largeurRendu = devInit.width;
	const uint32 hauteurRendu = devInit.height;

	NkIDevice *device = NkDeviceFactory::CreateAutoDetect(devInit);
	if (device == nullptr) {
		std::printf("[MaSalle] aucune API graphique disponible\n");
		return 1;
	}
	NkVulkanDevice *deviceVulkan = dynamic_cast<NkVulkanDevice *>(device);
	VkQueryPool queryPool = VK_NULL_HANDLE;
	float64 periodeTimestampNs = 0.0;
	PFN_vkCreateQueryPool creerQueryPool = nullptr;
	PFN_vkDestroyQueryPool detruireQueryPool = nullptr;
	PFN_vkCmdResetQueryPool reinitialiserQueries = nullptr;
	PFN_vkCmdWriteTimestamp ecrireTimestamp = nullptr;
	PFN_vkGetQueryPoolResults lireQueries = nullptr;
	HMODULE chargeurVulkan = LoadLibraryA("vulkan-1.dll");
	PFN_vkGetInstanceProcAddr obtenirFonctionInstance = chargeurVulkan != nullptr
		? reinterpret_cast<PFN_vkGetInstanceProcAddr>(
			GetProcAddress(chargeurVulkan, "vkGetInstanceProcAddr"))
		: nullptr;
	PFN_vkGetDeviceProcAddr obtenirFonctionDevice = chargeurVulkan != nullptr
		? reinterpret_cast<PFN_vkGetDeviceProcAddr>(
			GetProcAddress(chargeurVulkan, "vkGetDeviceProcAddr"))
		: nullptr;
	const uint64 nombreMaxFrames = std::max<uint64>(EnvU64("MASALLE_EXIT", 1024), 1024);
	const uint32 nombreQueries = static_cast<uint32>(nombreMaxFrames * 2);
	if (deviceVulkan != nullptr) {
		VkPhysicalDeviceProperties proprietes{};
		const auto obtenirProprietes = obtenirFonctionInstance != nullptr
			? reinterpret_cast<PFN_vkGetPhysicalDeviceProperties>(
				obtenirFonctionInstance(deviceVulkan->GetVkInstance(),
									   "vkGetPhysicalDeviceProperties"))
			: nullptr;
		if (obtenirProprietes == nullptr || obtenirFonctionDevice == nullptr) {
			std::printf("[Mesure] fonctions de mesure Vulkan indisponibles\n");
		} else {
		obtenirProprietes(
			static_cast<VkPhysicalDevice>(deviceVulkan->GetNativePhysicalDevice()),
			&proprietes);
		periodeTimestampNs = proprietes.limits.timestampPeriod;
		const VkDevice appareilVk = deviceVulkan->GetVkDevice();
		creerQueryPool = reinterpret_cast<PFN_vkCreateQueryPool>(
			obtenirFonctionDevice(appareilVk, "vkCreateQueryPool"));
		detruireQueryPool = reinterpret_cast<PFN_vkDestroyQueryPool>(
			obtenirFonctionDevice(appareilVk, "vkDestroyQueryPool"));
		reinitialiserQueries = reinterpret_cast<PFN_vkCmdResetQueryPool>(
			obtenirFonctionDevice(appareilVk, "vkCmdResetQueryPool"));
		ecrireTimestamp = reinterpret_cast<PFN_vkCmdWriteTimestamp>(
			obtenirFonctionDevice(appareilVk, "vkCmdWriteTimestamp"));
		lireQueries = reinterpret_cast<PFN_vkGetQueryPoolResults>(
			obtenirFonctionDevice(appareilVk, "vkGetQueryPoolResults"));
		VkQueryPoolCreateInfo queryInfo{};
		queryInfo.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO;
		queryInfo.queryType = VK_QUERY_TYPE_TIMESTAMP;
		queryInfo.queryCount = nombreQueries;
		if (proprietes.limits.timestampComputeAndGraphics && periodeTimestampNs > 0.0 &&
			creerQueryPool != nullptr && detruireQueryPool != nullptr &&
			reinitialiserQueries != nullptr && ecrireTimestamp != nullptr &&
			lireQueries != nullptr &&
			creerQueryPool(appareilVk, &queryInfo, nullptr, &queryPool) != VK_SUCCESS) {
			queryPool = VK_NULL_HANDLE;
		}
		}
	}
	// ── Deux renderers, et c'est voulu ─────────────────────────────────────
	//
	// Le premier POSSÈDE l'image : c'est lui qui appelle BeginFrame, Present et
	// EndFrame, et il ne dessine que du 2D.
	//
	// Le second dessine la salle, mais PAS à l'écran : dans une cible hors
	// écran, une texture qu'on peut relire. On affiche ensuite cette texture
	// dans la fenêtre, et on peut l'enregistrer en PNG.
	//
	// Pourquoi ce détour, alors que dessiner directement à l'écran marcherait ?
	// Deux raisons, et la seconde est celle qui compte pour ce livre :
	//   - une chaîne d'échange ne se relit pas, donc on ne peut pas la capturer,
	//     donc on ne peut pas vérifier une image autrement qu'à l'œil ;
	//   - au chapitre 9, il faudra dessiner DEUX fois, dans deux cibles
	//     différentes. Autant monter la machinerie maintenant, avec une seule.
	//
	// Un renderer par cible, et non une cible qu'on change : SetFinalColorTarget
	// reconstruit le graphe de rendu, et le faire à chaque image est banni.
	NkRendererConfig cfgEcran =
		NkRendererConfig::For2D(devInit.api, devInit.width, devInit.height);
	NkRenderer *rEcran = NkRenderer::Create(device, cfgEcran);
	if (rEcran == nullptr || !rEcran->Initialize()) {
		std::printf("[MaSalle] le renderer d'ecran n'a pas pu s'initialiser\n");
		NkDeviceFactory::Destroy(device);
		return 1;
	}

	NkOffscreenDesc od;
	od.width = largeurRendu;
	od.height = hauteurRendu;
	od.hasDepth = true;
	od.hdr = false;
	od.colorFmt = NkGPUFormat::NK_RGBA8_UNORM;
	od.readable = true;
	od.readback = true; // sans quoi Capture() ne peut rien relire
	od.name = "MaSalle_Cible";

	NkOffscreenTarget *cible = rEcran->CreateOffscreen(od);
	if (cible == nullptr) {
		std::printf("[MaSalle] cible hors ecran refusee\n");
		NkRenderer::Destroy(rEcran);
		NkDeviceFactory::Destroy(device);
		return 1;
	}

	NkRendererConfig cfgSalle =
		NkRendererConfig::ForGame(devInit.api, largeurRendu, hauteurRendu);
	cfgSalle.Disable(NK_SS_RENDER2D);
	cfgSalle.Disable(NK_SS_TEXT);
	cfgSalle.Disable(NK_SS_OVERLAY);
	cfgSalle.Enable(NK_SS_OFFSCREEN);

	// NK_SS_POST_PROCESS porte le tonemap, le bloom, le FXAA et le SSAO.
	// MASALLE_POST=0 le coupe : c'est l'expérience qui dit si un défaut
	// d'image vient de la scène ou d'un effet écran. Voir le journal de bord.
	if (EnvU64("MASALLE_POST", 1) == 0) {
		cfgSalle.Disable(NK_SS_POST_PROCESS);
	}

	NkRenderer *renderer = NkRenderer::Create(device, cfgSalle);
	if (renderer == nullptr || !renderer->Initialize()) {
		std::printf("[MaSalle] le renderer de la salle n'a pas pu s'initialiser\n");
		NkRenderer::Destroy(rEcran);
		NkDeviceFactory::Destroy(device);
		return 1;
	}
	renderer->SetFinalColorTarget(
		rEcran->GetTextures()->GetRHIHandle(cible->GetColorResult()));

	std::printf("[MaSalle] salle de %.1f m sur %.1f m, plafond a %.2f m\n",
				(double)kPiece, (double)kPiece, (double)kPlafond);

	const uint64 hzLue = EnvU64("MASALLE_HZ", 72);
	const uint64 hz = hzLue > 1 ? hzLue : 72;
	const float32 periodeAffichageSec = 1.f / (float32)hz;
	const uint64 imageDeSortie = EnvU64("MASALLE_EXIT", 0);
	const uint64 imageDeCapture = EnvU64("MASALLE_SHOT", 0);

	uint64 image = 0;
	uint64 echantillons = 0;
	uint64 imagesImmobiles = 0;
	bool tourne = true;
	bool aOrientationPrecedente = false;
	int64 sourisDeltaX = 0;
	int64 sourisDeltaY = 0;
	float32 lacetRad = 0.f;
	float32 tangageRad = 0.f;
	float64 instantPrecedentSec = 0.0;
	NkQuatf orientationPrecedente;
	NkQuatf orientationPreditePrecedente;
	float64 sommeErreurAvecDeg = 0.0;
	float64 sommeErreurSansDeg = 0.0;
	float32 maxErreurAvecDeg = 0.f;
	float32 maxErreurSansDeg = 0.f;
	std::vector<float64> tempsGpuMs;
	std::vector<float64> tempsCpuMs;
	const bool verrouillerVue = EnvU64("MASALLE_LOCK_VIEW", 0) != 0;
	uint64 framesRendues = 0;
	uint64 premiereFrameNs = 0;
	uint64 derniereFrameNs = 0;
	const bool modeFautif = EnvU64("MASALLE_MODE_FAUTIF", 0) != 0;
	const char *cheminJournal = getenv("MASALLE_JOURNAL");
	float64 positionObjetMm = 0.0;
	std::vector<uint64> misesAJourSceneParTrame;
	std::vector<int64> positionsObjetMmParTrame;

	while (tourne && fenetre.IsOpen()) {
		const float64 maintenantNs = (float64)NkChrono::Now().nanoseconds;
		const float64 maintenantSec = (maintenantNs - lancementNs) / 1000000000.0;

		NkEvent *ev = nullptr;
		while (NkEvents().PollEvent(ev)) {
			if (ev->As<NkWindowCloseEvent>() != nullptr) {
				tourne = false;
			}
			if (!verrouillerVue) {
				if (auto *mouvement = ev->As<NkMouseRawEvent>()) {
					sourisDeltaX += mouvement->GetDeltaX();
					sourisDeltaY += mouvement->GetDeltaY();
				}
			}
		}
		if (!tourne) break;

		lacetRad += (float32)sourisDeltaX * 0.0022f;
		tangageRad += (float32)sourisDeltaY * 0.0022f;
		sourisDeltaX = 0;
		sourisDeltaY = 0;

		const NkMat4f rotation = NkMat4f::RotationY(NkAngle::FromRad(lacetRad)) *
						 NkMat4f::RotationX(NkAngle::FromRad(tangageRad));
		const NkQuatf orientation = NkQuatf(rotation).Normalized();
		if (aOrientationPrecedente) {
			const float32 dtSeconds = (float32)(maintenantSec - instantPrecedentSec);
			const NkVec3f vitesse = VitesseAngulaire(orientationPrecedente, orientation, dtSeconds);
			const float32 erreurAvecDeg = ErreurAngulaireDeg(orientationPreditePrecedente, orientation);
			const float32 erreurSansDeg = ErreurAngulaireDeg(orientationPrecedente, orientation);
			sommeErreurAvecDeg += erreurAvecDeg;
			sommeErreurSansDeg += erreurSansDeg;
			if (erreurAvecDeg > maxErreurAvecDeg) maxErreurAvecDeg = erreurAvecDeg;
			if (erreurSansDeg > maxErreurSansDeg) maxErreurSansDeg = erreurSansDeg;
			if (erreurSansDeg <= 1e-6f) ++imagesImmobiles;
			++echantillons;
			orientationPreditePrecedente = Extrapoler(orientation, vitesse, periodeAffichageSec);
		} else {
			orientationPreditePrecedente = orientation;
			aOrientationPrecedente = true;
		}
		orientationPrecedente = orientation;
		instantPrecedentSec = maintenantSec;

		// Le pas de simulation est fixe, comme dans une boucle à 72 Hz.
		// Le cube avance de 1000 mm/s ; sa position est relevée en millimètres.
		const float64 pasSimulation = periodeAffichageSec;
		uint64 misesAJourScene = 0;
		const auto mettreAJourScene = [&]() {
			positionObjetMm += 1000.0 * pasSimulation;
			++misesAJourScene;
		};
		if (modeFautif) {
			// Version fautive : la scène est mise à jour dans la boucle des yeux.
			// for (uint32 oeil = 0; oeil < 2; ++oeil) {
			//     mettreAJourScene();
			//     DessinerOeil(oeil);
			// }
			for (uint32 oeil = 0; oeil < 2; ++oeil) {
				mettreAJourScene();
			}
		} else {
			// Version corrigée : la simulation avance une fois avant les yeux.
			mettreAJourScene();
		}
		misesAJourSceneParTrame.push_back(misesAJourScene);
		positionsObjetMmParTrame.push_back(static_cast<int64>(std::llround(positionObjetMm)));
		const float32 decalageYeux[2] = { -0.032f, 0.032f };
		float32 positionsObjetParOeil[2] = {};
		for (uint32 oeil = 0; oeil < 2; ++oeil) {
			positionsObjetParOeil[oeil] = -0.75f +
				static_cast<float32>(positionObjetMm / 1000.0) + decalageYeux[oeil];
		}
		const float32 positionObjetAffichee =
			(positionsObjetParOeil[0] + positionsObjetParOeil[1]) * 0.5f;

		if (rEcran->BeginFrame()) {
			NkICommandBuffer *cmd = rEcran->GetCmd();
			NkVulkanCommandBuffer *commandeVulkan =
				dynamic_cast<NkVulkanCommandBuffer *>(cmd);
			const uint32 indexQuery = static_cast<uint32>(framesRendues * 2);
			const bool requeteGpuPossible = queryPool != VK_NULL_HANDLE &&
				commandeVulkan != nullptr && indexQuery + 1 < nombreQueries;
			if (requeteGpuPossible) {
				reinitialiserQueries(commandeVulkan->GetVkCommandBuffer(), queryPool,
								indexQuery, 2);
				ecrireTimestamp(commandeVulkan->GetVkCommandBuffer(),
								VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, queryPool,
								indexQuery);
			}
			const auto debutTravailCpu = std::chrono::steady_clock::now();

			NkRender3D *r3d = renderer->GetRender3D();

			// Ce que BeginFrame ferait si ce renderer possédait l'image. En
			// mode partagé, on le rejoue à la main. Oublier ResetFrame piétine
			// les tampons uniformes d'une image à l'autre.
			renderer->FlushGraphRebuilds();
			r3d->ResetFrame();
			if (auto *mc = renderer->GetMaterialCollection()) {
				mc->Upload();
			}

			NkCamera3DData cd;
			// À hauteur d'yeux, un mètre en avant du mur du fond, regardant
			// la porte. Une caméra fixe : la tête arrive au chapitre 7.
			cd.position = { 0.30f, kYeux, 1.20f };
				cd.target = cd.position + orientation * NkVec3f(0.f, 0.f, -1.f);
			cd.up = orientation * NkVec3f(0.f, 1.f, 0.f);
			cd.fovY = 70.f;
			cd.aspect = (float32)largeurRendu / (float32)hauteurRendu;
			cd.nearPlane = 0.05f;
			cd.farPlane = 100.f;

			NkSceneContext sctx;
			sctx.camera = NkCamera3D(cd);
			sctx.time = (float32)image / 60.f;
			// La part de lumière qui vient du ciel (0 = aucune, 1 = toute).
			r3d->SetIBLStrength(0.35f);

			NkLightDesc soleil;
			soleil.type = NkLightType::NK_DIRECTIONAL;
			soleil.direction = { -0.5f, -1.f, -0.35f };
			soleil.color = { 1.f, 0.96f, 0.88f };
			soleil.intensity = 3.f;
			soleil.castShadow = EnvU64("MASALLE_OMBRES", 0) != 0;
			sctx.lights.PushBack(soleil);

			r3d->BeginScene(sctx);
			SoumettreLaSalle(r3d, renderer->GetMeshSystem());
			Pave(r3d, renderer->GetMeshSystem(),
				 { positionObjetAffichee, 1.10f, -0.45f },
				 { 0.24f, 0.24f, 0.24f }, { 0.90f, 0.12f, 0.06f }, 0.65f);

			// Le graphe de la salle s'exécute sur le command buffer de l'écran,
			// AVANT son Present : deux passes imbriquées sont interdites.
			if (auto *graph = renderer->GetRenderGraph()) {
				graph->Execute(cmd);
			}
			const auto finTravailCpu = std::chrono::steady_clock::now();
			tempsCpuMs.push_back(std::chrono::duration<float64, std::milli>(
				finTravailCpu - debutTravailCpu).count());
			if (requeteGpuPossible) {
				ecrireTimestamp(commandeVulkan->GetVkCommandBuffer(),
								VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, queryPool,
								indexQuery + 1);
			}
			// La texture, montrée dans la fenêtre. C'est tout ce que fait le
			// renderer d'écran : recopier une image déjà faite.
			if (auto *r2d = rEcran->GetRender2D()) {
				r2d->DrawImage(cible->GetColorResult(),
							   { 0.f, 0.f, (float32)devInit.width,
								 (float32)devInit.height });
			}

			rEcran->Present();
			rEcran->EndFrame();
			const uint64 finFrameNs = NkChrono::Now().nanoseconds;
			if (framesRendues == 0) {
				premiereFrameNs = finFrameNs;
			}
			derniereFrameNs = finFrameNs;
			++framesRendues;
		}

		++image;

		// La capture, à une image nommée : déterministe, reproductible, et
		// c'est elle qui fait les figures du livre.
		if (imageDeCapture != 0 && image == imageDeCapture) {
			const char *chemin = getenv("MASALLE_SHOT_PATH");
			if (chemin == nullptr || *chemin == '\0') {
				chemin = "masalle.png";
			}
			const bool ok = cible->Capture(chemin);
			std::printf("[MaSalle] capture image %llu -> %s (%s)\n",
						(unsigned long long)image, chemin, ok ? "ok" : "echec");
		}

		if (echantillons >= 1000 || (imageDeSortie != 0 && image >= imageDeSortie)) {
			tourne = false;
		}
	}
	if (queryPool != VK_NULL_HANDLE && deviceVulkan != nullptr && framesRendues > 0) {
		device->WaitIdle();
		std::vector<uint64> horodatages(static_cast<std::size_t>(framesRendues) * 2);
		const VkResult resultatQueries = lireQueries(
			deviceVulkan->GetVkDevice(), queryPool, 0,
			static_cast<uint32>(horodatages.size()),
			horodatages.size() * sizeof(uint64), horodatages.data(),
			sizeof(uint64), VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WAIT_BIT);
		if (resultatQueries == VK_SUCCESS) {
			for (uint64 i = 0; i + 1 < horodatages.size(); i += 2) {
				if (horodatages[i + 1] >= horodatages[i]) {
					tempsGpuMs.push_back((horodatages[i + 1] - horodatages[i]) *
									 periodeTimestampNs / 1000000.0);
				}
			}
		}
	}
	if (cheminJournal != nullptr && *cheminJournal != '\0') {
		const bool mesuresCompletes = tempsGpuMs.size() == framesRendues &&
			tempsCpuMs.size() == framesRendues &&
			misesAJourSceneParTrame.size() == framesRendues &&
			positionsObjetMmParTrame.size() == framesRendues;
		if (mesuresCompletes) {
			std::ofstream journal(cheminJournal, std::ios::out | std::ios::trunc);
			if (journal.is_open()) {
				for (uint64 i = 0; i < framesRendues; ++i) {
					journal << "trame : " << (i + 1)
							<< ", gpu : " << std::llround(tempsGpuMs[i] * 1000.0)
							<< ", cpu : " << std::llround(tempsCpuMs[i] * 1000.0)
							<< ", scene : " << misesAJourSceneParTrame[i]
							<< ", position : " << positionsObjetMmParTrame[i] << '\n';
				}
			} else {
				std::printf("[Mesure] impossible d'ecrire le journal %s\n", cheminJournal);
			}
		} else {
			std::printf("[Mesure] releve incomplet : GPU %llu/%llu trames\n",
					(unsigned long long)tempsGpuMs.size(),
					(unsigned long long)framesRendues);
		}
	}

	const auto mediane = [](std::vector<float64> valeurs) -> float64 {
		if (valeurs.empty()) return -1.0;
		std::sort(valeurs.begin(), valeurs.end());
		const std::size_t milieu = valeurs.size() / 2;
		if (valeurs.size() % 2 != 0) return valeurs[milieu];
		return (valeurs[milieu - 1] + valeurs[milieu]) * 0.5;
	};
	const uint64 pixelsParOeil = static_cast<uint64>(largeurRendu) * hauteurRendu;
	const uint64 cadenceCentiHz = framesRendues > 1 && derniereFrameNs > premiereFrameNs
		? static_cast<uint64>((framesRendues - 1) * 100000000000ULL /
							 (derniereFrameNs - premiereFrameNs))
		: 0;
	std::printf("[Mesure] echelle : %llu, pixels : %llu, gpu : ",
			(unsigned long long)echelleMesure,
			(unsigned long long)pixelsParOeil);
	if (tempsGpuMs.empty()) {
		std::printf("INDISPONIBLE");
	} else {
		std::printf("%.0f", (double)(mediane(tempsGpuMs) * 1000.0));
	}
	std::printf(", cpu : %.0f, cadence : %llu, images : %llu, gpu_valides : %llu\n",
			(double)(mediane(tempsCpuMs) * 1000.0),
			(unsigned long long)cadenceCentiHz,
			(unsigned long long)framesRendues,
			(unsigned long long)tempsGpuMs.size());
	if (queryPool != VK_NULL_HANDLE && deviceVulkan != nullptr) {
		detruireQueryPool(deviceVulkan->GetVkDevice(), queryPool, nullptr);
	}
	if (echantillons != 0) {
		std::printf("avec prediction : moyenne %.6f deg, max %.6f deg, sur %llu images\n",
				(double)(sommeErreurAvecDeg / (float64)echantillons), (double)maxErreurAvecDeg,
				(unsigned long long)echantillons);
		std::printf("sans prediction : moyenne %.6f deg, max %.6f deg, sur %llu images\n",
				(double)(sommeErreurSansDeg / (float64)echantillons), (double)maxErreurSansDeg,
				(unsigned long long)echantillons);
		std::printf("images immobiles : %llu sur %llu\n",
				(unsigned long long)imagesImmobiles, (unsigned long long)echantillons);
	}
	std::printf("[MaSalle] %llu images\n", (unsigned long long)image);

	NkRenderer::Destroy(renderer);
	NkRenderer::Destroy(rEcran);
	NkDeviceFactory::Destroy(device);
	if (chargeurVulkan != nullptr) {
		FreeLibrary(chargeurVulkan);
	}
	return 0;
}
