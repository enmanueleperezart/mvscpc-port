// SPDX-License-Identifier: GPL-3.0-only
// Where this game's ROMs have the portraits of its icon (rom_icon.cpp): the numbers of their tiles, where each goes on
// the screen and the addresses of their colours in the program. The pictures and the colours stay in the ROMs.
#pragma once

#include <cstddef>
#include <cstdint>

namespace port::rom_icon {

struct Tile {
    int16_t x, y;
    uint32_t tile;
    uint8_t flip, palette, w, h; // (flip: 1 sideways, 2 upside down; w, h: 16 x 16 tiles)
};
inline constexpr int kRamp = 6;
struct Portrait {
    size_t first, count;          // its tiles
    int left, top, right, bottom; // the part of the screen taken
    double scale;
    int x, y; // where it goes in the icon, 1024 x 1024
    bool turned;
    int side; // (two portraits: -1 left, 1 right)
    uint32_t ramp[kRamp]; // the rays behind it
    double more;          // ... and how much brighter
};

// The game's data all this reads, summed: another set's is not drawn
inline constexpr uint32_t kSum = 0xEE6700B6;
inline constexpr bool kWeb = false;
// Two portraits: where the line between them is, at the icon's top and bottom (one: -1)
inline constexpr int kSeamTop = 512, kSeamBottom = 512;
inline constexpr uint32_t kFrame[5] = {0x7A3A10, 0xA85C18, 0xD88C28, 0xF8C048, 0xFFF0B0};
inline constexpr uint32_t kPalettes[] = {0x1D2FC4, 0x1D2FE4, 0x1D3004, 0x1D2C04, 0x1D2C24, 0x1D2C44};
inline constexpr Portrait kPortraits[] = {
    // Mega Man
    {0, 35, 0, 0, 120, 224, 4.4, -16, 36, false, -1, {0x401004, 0x783008, 0xB85C0C, 0xE89018, 0xF8C030, 0xFFF080}, 0},
    // Venom
    {35, 26, 264, 0, 384, 224, 4.4, 512, 36, false, 1, {0x1C0838, 0x380C50, 0x641060, 0x9C1C80, 0xD03CA0, 0xF880C0}, 0},
};
inline constexpr Tile kTiles[] = {
    {-8, 192, 0x1BC9F, 1, 1, 1, 2}, {-8, 96, 0x1BC9E, 1, 1, 1, 1}, {8, 160, 0x1A45F, 2, 1, 1, 1}, {8, 80, 0x1BC8D, 1, 1, 1, 1},
    {8, 48, 0x1BC89, 1, 0, 1, 2}, {8, 96, 0x1BCA8, 1, 1, 2, 3}, {24, 32, 0x1BC86, 1, 0, 1, 4}, {24, 16, 0x1BC8A, 1, 0, 1, 1},
    {8, 176, 0x1BCC0, 1, 1, 3, 3}, {40, 144, 0x1AFF0, 3, 0, 1, 1}, {40, 128, 0x1BC93, 1, 1, 1, 1}, {40, 80, 0x1BC87, 1, 0, 1, 3},
    {40, 64, 0x1B79F, 1, 0, 1, 1}, {40, 48, 0x1B79F, 1, 0, 1, 1}, {40, 16, 0x1BC88, 1, 0, 1, 2}, {40, 0, 0x1A45F, 2, 0, 1, 1},
    {56, 192, 0x1B792, 1, 1, 1, 1}, {56, 176, 0x1B792, 1, 1, 1, 1}, {56, 48, 0x1B79F, 1, 0, 1, 1}, {72, 192, 0x1B792, 1, 1, 1, 1},
    {56, 64, 0x1BC9C, 1, 0, 2, 1}, {72, 48, 0x1B79F, 1, 0, 1, 1}, {56, 0, 0x1BC84, 1, 0, 2, 3}, {88, 192, 0x1B792, 1, 1, 1, 1},
    {56, 80, 0x1BCAC, 1, 2, 3, 3}, {88, 48, 0x1BC82, 1, 1, 1, 2}, {56, 208, 0x1BCC3, 1, 1, 4, 1}, {104, 192, 0x1B792, 1, 1, 1, 1},
    {72, 176, 0x1BCDC, 1, 1, 3, 1}, {24, 160, 0x1BCD3, 1, 1, 6, 1}, {56, 128, 0x1BCA0, 1, 0, 4, 2}, {104, 80, 0x1BC9A, 1, 0, 1, 3},
    {104, 64, 0x1BC83, 1, 1, 1, 1}, {104, 48, 0x1BC8C, 1, 1, 1, 1}, {88, 0, 0x1BC70, 1, 1, 2, 3}, {360, 144, 0x1B952, 0, 3, 2, 2},
    {360, 128, 0x1B94F, 0, 3, 1, 1}, {344, 64, 0x1B93F, 0, 4, 1, 1}, {328, 176, 0x1B957, 0, 3, 4, 3}, {328, 80, 0x1B93D, 0, 4, 2, 6},
    {312, 144, 0x1B944, 0, 4, 1, 1}, {312, 80, 0x1B919, 0, 3, 1, 4}, {312, 16, 0x1B91D, 0, 3, 1, 1}, {296, 160, 0x1B940, 0, 4, 2, 3},
    {296, 144, 0x1B954, 0, 4, 1, 1}, {296, 128, 0x1B948, 0, 5, 1, 1}, {296, 112, 0x1B947, 0, 5, 1, 1}, {296, 96, 0x1B937, 0, 3, 1, 1},
    {296, 80, 0x1B826, 0, 3, 1, 1}, {296, 32, 0x1B92D, 0, 3, 3, 1}, {280, 32, 0x1B938, 0, 3, 1, 1}, {280, 0, 0x1B917, 0, 3, 2, 2},
    {264, 208, 0x1B970, 0, 3, 4, 1}, {264, 176, 0x1B95B, 0, 5, 2, 2}, {264, 160, 0x1B942, 0, 4, 2, 1}, {264, 112, 0x1B945, 0, 5, 2, 3},
    {264, 80, 0x1B925, 0, 3, 2, 2}, {264, 48, 0x1B920, 0, 3, 5, 2}, {264, 32, 0x1B938, 0, 3, 1, 1}, {264, 16, 0x1B938, 0, 3, 1, 1},
    {264, 0, 0x1B912, 0, 3, 1, 1},
};

} // namespace port::rom_icon
