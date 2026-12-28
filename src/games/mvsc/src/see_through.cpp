// SPDX-License-Identifier: GPL-3.0-only
//
// Marvel vs. Capcom: the fighters' shadows and what the game draws as a mesh, half there (video/see_through.h).
// Only the picture: the game runs the same. The shadows are objects of colour set 0E (mvsc.h, kShadowSet), told by their tiles
// too, 3F775-3F794 (the ovals of Marvel Super Heroes vs. Street Fighter, found again here).
//
// The airship's beam of light is painted in the third scroll screen, over the city: twelve pictures of the city with it and
// one without, shown in turns, a frame each, to look see-through. Here the city stays, and the picture with the beam is half
// there over the one without. The stage's own step does it (0CCEC8): from a list of the pictures, every other one the one
// without, 0, it puts where the picture is in the map. The other things that flash are left as they are.
#include "mvsc.h"

#include "machine.h"
#include "../../../video/see_through.h"

namespace cps2recomp {

namespace {
    using namespace mvsc;

    constexpr uint8_t kAirship = 2;
    // The third scroll screen's record, and in it what the airship's start puts there and no other stage's (0CCE58)
    constexpr uint32_t kBeam = 0xFF42E0, kBeamPalettes = kBeam + 0x48, kAirshipPalettes = 0x0CCE6C;

    // (the record outlives the stage, and the versus screen before the next fight is painted in the same screen and map: the
    // city's first tiles have to be there too)
    constexpr uint32_t kCity = 0x910070;
    bool overTheCity = false;

    bool SteadyBeam() {
        return overTheCity && FeatureOn("smooth_meshes") && !OnlinePlay() && Ram8(kStage) == kAirship && Ram32(kBeamPalettes) == kAirshipPalettes;
    }
    // (the pictures' places, 0CD086: two maps, in each two across, 0x400 apart, and four down, 0x200; the first is the one
    // without the beam. The camera moves them less than that)
    bool OverTheCity(int which, native_video::ScreenPlace &place) {
        if (which != 2 || (place.map != 0x9100 && place.map != 0x91C0)) {
            return false;
        }
        place = {0x9100, static_cast<uint16_t>(place.x & 0x3FF), static_cast<uint16_t>(place.y & 0x1FF)};
        return true;
    }
} // namespace

void SeeThroughBeforeFrame(Machine &machine) {
    static constexpr auto kShadow = [](uint32_t tile, uint16_t attributes) {
        return (attributes & 0x1F) == mvsc::kShadowSet && tile >= 0x3F775 && tile <= 0x3F794;
    };
    overTheCity = machine.Read16(kCity) == 0x0BB2 && machine.Read16(kCity + 4) == 0x0BB7;
    machine.video.seeThrough = FeatureOn("soft_shadows") ? +kShadow : nullptr;
    machine.video.SetSmoothMeshes(FeatureOn("smooth_meshes"));
    machine.video.seeThroughScreen = SteadyBeam() ? OverTheCity : nullptr;
}

void RegisterSeeThrough() {
    // (Magneto, who helps, and Jin: their rays, dots and blurs are drawn as they came, though parts of them look like a mesh)
    native_video::MeshTiles::LeftAlone() = {{0x2F330, 0x2F4BF}, {0x38C32, 0x3BB6F}};
    // (the turn of the picture without it: the last one stays, moved with the camera as ever)
    AddHook(HookAt(0x0CCEE6), "AirshipBeam", [](M68K &c) {
        if (!SteadyBeam() || (c.d[0] & 0x7FFF) != 0) {
            return false;
        }
        Return(c);
        return true;
    });
    TheGame().features.push_back({"soft_shadows", "Display", "See-through shadows",
                                  "The fighters' shadows are half see-through: the floor is seen under them. The board can only draw them solid.",
                                  kFeatureEnhanced});
    TheGame().features.push_back({"smooth_meshes", "Display", "Real transparency",
                                  "What the game draws as a mesh of dots, to look see-through, is drawn whole and really half see-through.",
                                  kFeatureEnhanced});
}

} // namespace cps2recomp
