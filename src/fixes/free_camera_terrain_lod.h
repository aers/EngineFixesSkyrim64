#pragma once

namespace Fixes::FreeCameraTerrainLOD
{
    namespace detail
    {
        inline SafetyHookInline orig_BGSTerrainManager_Update;

        inline void BGSTerrainManager_Update(RE::BGSTerrainManager* a_this, const RE::NiPoint3& a_viewPos, const std::int32_t& a_updateType)
        {
            // only the background update passes 0
            // it uses PlayerCamera's cached position, which stays at the player in the free camera, while the player update uses the camera
            // so the two keep splitting and merging the same LOD blocks
            if (a_updateType == 0) {
                const auto* playerCamera = RE::PlayerCamera::GetSingleton();
                const auto* worldCamera = RE::Main::WorldRootCamera();
                if (playerCamera && worldCamera && playerCamera->IsInFreeCameraMode()) {
                    const RE::NiPoint3 cameraPos = worldCamera->world.translate;
                    orig_BGSTerrainManager_Update.unsafe_call(a_this, &cameraPos, &a_updateType);
                    return;
                }
            }

            orig_BGSTerrainManager_Update.unsafe_call(a_this, &a_viewPos, &a_updateType);
        }
    }

    inline void Install()
    {
        const REL::Relocation target{ RELOCATION_ID(31017, 31802) };
        detail::orig_BGSTerrainManager_Update = safetyhook::create_inline(target.address(), detail::BGSTerrainManager_Update);

        REX::INFO("installed free camera terrain lod fix"sv);
    }
}
