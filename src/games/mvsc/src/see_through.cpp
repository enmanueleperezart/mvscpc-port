// SPDX-License-Identifier: GPL-3.0-only
//
// Marvel vs. Capcom: the fighters' shadows and what the game draws as a mesh, half there (video/see_through.h).
// Only the picture: the game runs the same. The shadows are objects of colour set 0E (mvsc.h, kShadowSet), told by their tiles
// too, 3F775-3F794 (the ovals of Marvel Super Heroes vs. Street Fighter, found again here).
#include "mvsc.h"

#include "machine.h"

namespace cps2recomp {

void SeeThroughBeforeFrame(Machine &machine) {
    static constexpr auto kShadow = [](uint32_t tile, uint16_t attributes) {
        return (attributes & 0x1F) == mvsc::kShadowSet && tile >= 0x3F775 && tile <= 0x3F794;
    };
    machine.video.seeThrough = FeatureOn("soft_shadows") ? +kShadow : nullptr;
    machine.video.SetSmoothMeshes(FeatureOn("smooth_meshes"));
}

void RegisterSeeThrough() {
    TheGame().features.push_back({"soft_shadows", "Display", "See-through shadows",
                                  "The fighters' shadows are half see-through: the floor is seen under them. The board can only draw them solid.",
                                  kFeatureEnhanced});
    TheGame().features.push_back({"smooth_meshes", "Display", "Real transparency",
                                  "What the game draws as a mesh of dots, to look see-through, is drawn whole and really half see-through.",
                                  kFeatureEnhanced});
}

} // namespace cps2recomp
