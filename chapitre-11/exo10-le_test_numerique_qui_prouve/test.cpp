#include "NKXR/NKXR.h"

#include <cmath>
#include <cstdint>
#include <iostream>

using namespace nkentseu::xr;

int main() {
    NkXrSessionDesc desc;
    desc.backend = NkXrBackendType::NK_XR_BACKEND_SIMULATOR;
    desc.window = nullptr;
    desc.simulator.poseFixed = true;
    desc.simulator.yawDegrees = 0.0f;
    desc.simulator.pitchDegrees = 0.0f;
    desc.simulator.position = {0.0f, 1.7f, 0.0f};
    desc.simulator.displayHz = 72.0f;

    NkXrSession* session = NkXrSession::Create(desc);
    if (session == nullptr || !session->Begin()) {
        NkXrSession::Destroy(session);
        return 1;
    }

    NkXrSwapchainDesc swapchainDesc;
    swapchainDesc.width = 640;
    swapchainDesc.height = 720;
    swapchainDesc.imageCount = 3;
    swapchainDesc.eye = NkXrEye::NK_XR_EYE_LEFT;
    swapchainDesc.name = "test-numerique";
    NkXrSwapchain* swapchain = session->CreateSwapchain(swapchainDesc);
    if (swapchain == nullptr) {
        NkXrSession::Destroy(session);
        return 1;
    }

    const NkXrSpace espaceStage(NkXrSpaceType::NK_XR_SPACE_STAGE);

    for (std::int64_t numero = 1; numero <= 10; ++numero) {
        NkXrFrameState frame;
        if (!session->WaitFrame(frame) || !session->BeginFrame()) {
            session->DestroySwapchain(swapchain);
            NkXrSession::Destroy(session);
            return 1;
        }

        NkXrView vues[NK_XR_EYE_COUNT];
        if (!session->LocateViews(espaceStage, frame.predictedDisplayTime, vues)) {
            NkXrFrameEndInfo endInfo;
            endInfo.displayTime = frame.predictedDisplayTime;
            session->EndFrame(endInfo);
            session->DestroySwapchain(swapchain);
            NkXrSession::Destroy(session);
            return 1;
        }

        std::uint32_t indexImage = 0;
        if (!swapchain->AcquireImage(indexImage) || !swapchain->ReleaseImage()) {
            NkXrFrameEndInfo endInfo;
            endInfo.displayTime = frame.predictedDisplayTime;
            session->EndFrame(endInfo);
            session->DestroySwapchain(swapchain);
            NkXrSession::Destroy(session);
            return 1;
        }

        // Les horloges monotones ont des origines différentes entre processus.
        // On relève la date prévue sur une ligne de temps relative, en utilisant
        // la période renvoyée par WaitFrame pour chacune des dix trames.
        const std::int64_t instantMicrosecondes =
            numero * frame.predictedDisplayPeriod / 1000;
        const long xMilli = std::lround(vues[0].position.x * 1000.0f);
        const long yMilli = std::lround(vues[0].position.y * 1000.0f);

        std::cout << "trame : " << numero << ", instant : " << instantMicrosecondes
                  << ", image : " << indexImage << ", x : " << xMilli
                  << ", y : " << yMilli << '\n';

        NkXrFrameEndInfo endInfo;
        endInfo.displayTime = frame.predictedDisplayTime;
        if (!session->EndFrame(endInfo)) {
            session->DestroySwapchain(swapchain);
            NkXrSession::Destroy(session);
            return 1;
        }
    }

    session->DestroySwapchain(swapchain);
    NkXrSession::Destroy(session);
    return 0;
}
