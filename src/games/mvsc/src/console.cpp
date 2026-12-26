// SPDX-License-Identifier: GPL-3.0-only
//
// Marvel vs. Capcom: what the console menu (runtime/console.h, port/console.h) needs to know of the game. Found
// by running it: the show with a coin put in, the character choice with its sounds traced, the two speeds compared.
#include "start_button.h"
#include "console.h"
#include "alternative.h"
#include "battle.h"
#include "tag.h"
#include "mvsc.h"

#include "machine.h"

#include <cstring>

namespace cps2recomp {

namespace {
    using namespace mvsc;

    // The object tiles of the game's letters: small ones by their ASCII code, and the slanted ones of the rankings, which the
    // Dreamcast's menus are written in (the large outlined ones, 16AC0 on, are not used: they are not in those menus)
    constexpr uint32_t kSmall = 0x16800, kDigits = 0x16A00, kLetters = 0x16A11;
    // The sounds of the character choice (the queue's requests as it asks for them): the cursor, a character taken; and Start's
    constexpr uint8_t kSounds[] = {0x31, 0x32, 0x39};
    // The round's speed: how often a frame is skipped (0 never, 06 turbo 1, 04 turbo 2), and whether it is, set from the
    // operator's setting as a round starts (012072)
    constexpr uint32_t kTurbo = 0xFF4118, kTurboOn = 0xFF4119, kSpeedSetting = 0xFFF960, kDifficulty = 0xFFF956;

    void Request(uint16_t code, uint32_t with) {
        const uint16_t at = Ram16(kSoundQueueEnd) & kSoundQueueMask;
        SetRam32(kSoundQueue + at, code);
        SetRam32(kSoundQueue + at + 4, with);
        SetRam32(kSoundQueue + at + 8, 0);
        SetRam32(kSoundQueue + at + 12, 0);
        SetRam16(kSoundQueueEnd, static_cast<uint16_t>((at + 0x10) & kSoundQueueMask));
    }

    uint32_t Glyph(int font, char c) {
        if (c <= ' ' || c > '~') {
            return 0;
        }
        if (font == 0) {
            return kSmall + static_cast<uint8_t>(c);
        }
        if (c >= 'a' && c <= 'z') {
            c = static_cast<char>(c - 32);
        }
        const bool letter = c >= 'A' && c <= 'Z', digit = c >= '0' && c <= '9';
        if (font == 2) {
            return 0;
        }
        return letter ? kLetters + static_cast<uint32_t>(c - 'A') : digit ? kDigits + static_cast<uint32_t>(c - '0')
               : c == '.' ? 0x169FEu : c == '-' ? 0x169FDu : 0u;
    }
    // Their pens: the small ones' ramp is 0-5 and 7, their shadow 6; the large ones' 0 (yellow, below) to 9 (orange,
    // above), A dark and B-D the light outline
    int Pen(int font, int pen) {
        if (font == 0) {
            return pen == 6 ? 6 : std::min(pen, 5);
        }
        return pen <= 9 ? pen * 5 / 9 : pen == 10 ? 6 : std::min(pen - 4, 9);
    }
    // (the colours the rankings show them in)
    constexpr uint32_t kGold[10] = {0xFFFF00, 0xFFDD00, 0xFFBB00, 0xFFAA00, 0xFF8800, 0xFF5500, 0x220066, 0x00CCCC, 0x11AAAA, 0x227788};

    // "FREE PLAY", "INSERT COIN" and the title's lines say PRESS START, and the credits are not counted: the words are
    // data in the program ROM, each ending with @, changed in the copy the game reads
    void Words(bool ours) {
        static const struct {
            const char *was, *is;
        } kWords[] = {
            {"    FREE PLAY@", "  PRESS START@"},
            {"    INSERT COIN@", "    PRESS START@"},
            {"  INSERT COIN@", "  PRESS START@"},
            {"INSERT COIN@", "PRESS START@"},
            {"     INSERT COIN     @", "     PRESS START     @"},
            {"  INSERT COIN  @", "  PRESS START  @"},
            {"PUSH START BUTTON@", "   PRESS START   @"},
            {"PRESS 1 OR 2 START BUTTON@", "       PRESS START       @"},
            {" PRESS 1P START BUTTON@", "      PRESS START     @"},
            {" PRESS 2P START BUTTON@", "      PRESS START     @"},
            {"CREDIT  X@", "         @"},
            {"CREDITS X@", "         @"},
        };
        constexpr uint32_t kFrom = 0x5200, kTo = 0x57A0; // (where the program keeps them)
        struct Change {
            uint32_t at;
            size_t size;
            uint8_t was[2][32], is[32];
        };
        static std::vector<Change> changes;
        static bool found = false, now = false;
        if (!found) {
            found = true;
            for (const auto &word : kWords) {
                const size_t size = strlen(word.was);
                for (uint32_t at = kFrom; at + size < kTo; at++) {
                    if (memcmp(Program(at), word.was, size) == 0 &&
                        std::none_of(changes.begin(), changes.end(), [&](const Change &c) { return at >= c.at && at < c.at + c.size; })) {
                        Change c = {at, size, {}, {}};
                        memcpy(c.was[0], Program(at), size);
                        memcpy(c.was[1], ProgramOpcodes(at), size);
                        memcpy(c.is, word.is, size);
                        changes.push_back(c);
                    }
                }
            }
        }
        if (ours != now) {
            now = ours;
            for (const Change &c : changes) {
                memcpy(Program(c.at), ours ? c.is : c.was[0], c.size);
            }
        }
    }

    // The panel's large words are objects, a word each: its PRESS START in place of FREE PLAY and INSERT COIN, its middle
    // where theirs was
    void PanelWords(uint16_t *list, int &last) {
        PressStartButton(list, last, kSmall);
        constexpr uint16_t kPressStart = 0x6C50, kFreePlay = 0x6C57, kInsertCoin = 0x6C60; // (of the second 65,536 tiles)
        constexpr int kWide = 7;
        // (a survival's other side is the computer's, which the game takes to be a player who has gone: nobody is asked to
        // go on, nor to come in; nor in a match of teams, where everyone is in and all choose again. The words are the tiles
        // 16C10-16C19, the count's digits, and 16C50-16C9F; before them, 16C40 on, NEW HERO)
        const bool survival = SurvivalOn(), alone = survival || (FeatureOn("cross_fever") && tag::Routing());
        for (int n = 0; n <= last; n += 4) {
            const uint16_t tile = list[n + 2];
            if (alone && (list[n + 1] & 0x6000) == 0x2000 && ((tile >= 0x6C10 && tile <= 0x6C19) || (tile >= (survival ? 0x6C40 : 0x6C50) && tile <= 0x6C9F))) {
                list[n + 1] = static_cast<uint16_t>((list[n + 1] & 0xFC00) | 0x100); // (under the picture)
                continue;
            }
            if ((list[n + 1] & 0x6000) == 0x2000 && (list[n + 2] == kFreePlay || list[n + 2] == kInsertCoin) && !(list[n + 3] & 0xF000)) {
                const int wide = ((list[n + 3] >> 8) & 0x0F) + 1;
                list[n] = static_cast<uint16_t>((list[n] & 0xE000) | ((list[n] + (wide - kWide) * 8) & 0x1FFF));
                list[n + 2] = kPressStart;
                list[n + 3] = static_cast<uint16_t>((list[n + 3] & 0x00FF) | ((kWide - 1) << 8));
            }
        }
    }

    ConsoleGame g_console;
} // namespace

void ConsoleBeforeFrame(Machine &machine) {
    const bool on = FeatureOn("console_menu") && !OnlinePlay();
    Words(on);
    machine.video.objectsTaken = on ? PanelWords : nullptr;
    // (the title that waits for Start: the count of credits is not drawn, nor its other words under the menu)
    static constexpr auto kCount = [](uint32_t tile, uint16_t) { return tile >= kSmall + '0' && tile <= kSmall + '9'; };
    static constexpr auto kAllWords = [](uint32_t tile, uint16_t) { return tile > kSmall && tile < kSmall + 0x80; };
    static bool mine = false;
    const bool hide = on && g_console.coinsNeeded && g_console.coinTitle();
    if (hide) {
        machine.video.hideObject = g_console.menuShown ? +kAllWords : +kCount;
    } else if (mine) {
        machine.video.hideObject = nullptr;
    }
    mine = hide;
}

void RegisterConsole() {
    ConsoleGame &c = g_console;
    c.booted = [] { return Ram16(kSoundQueueEnd) != 0 || Ram8(kShowStep) != 0; };
    c.playing = [] { return Ram8(kPlaying) != 0; };
    c.playersIn = [] { return static_cast<int>(Ram8(kPlayersIn) & 3); };
    c.coinTitle = [] { return Ram8(kPlaying) == 0 && Ram8(kCredits) != 0; };
    c.fighting = [] { return Ram8(kPlaying) != 0 && Ram16(kGameStep) == kGameMatch && Ram8(kFight) == kFighting; };
    c.versusOver = [] { return Ram8(kPlaying) != 0 && Ram16(kGameStep) != kGameMatch && (Ram8(kPlayersIn) & 3) != 3; };
    c.credits = [](int count) { SetRam8(kCredits, static_cast<uint8_t>(count)); };
    // (the stages' order is taken from the random numbers when a game begins; 001920: those)
    c.shuffle = [](uint32_t with) { SetRam16(0xFF4494, static_cast<uint16_t>((with * 40503u >> 4) | 1)); };
    c.glyph = Glyph;
    c.pen = Pen;
    c.gold = kGold;
    c.sound = [](Machine &, ConsoleGame::Sound sound) { Request(kSounds[sound], 0x1000); };
    c.tune = [](Machine &, int code) {
        Request(0xFF05, 0);
        if (code) {
            Request(static_cast<uint16_t>(code), 0);
        }
    };
    // (000C54: the queue's oldest request written to the sound CPU's memory, if it has taken the last)
    c.forgetSounds = [] { SetRam16(0xFF27D4, Ram16(kSoundQueueEnd)); };
    c.soundsAsked = [] { return Ram16(kSoundQueueEnd); };
    c.forgetSoundsFrom = [](uint16_t end) {
        const int next = Ram16(0xFF27D4), now = Ram16(kSoundQueueEnd);
        // (one of them may have been handed over already: then up to there)
        const bool past = ((next - end) & kSoundQueueMask) <= ((now - end) & kSoundQueueMask);
        SetRam16(kSoundQueueEnd, past ? static_cast<uint16_t>(next) : end);
    };
    c.soundWhileStopped = [](Machine &machine) {
        constexpr uint32_t kNext = 0xFF27D4;
        static constexpr uint8_t kPlaces[12] = {0x07, 0x09, 0x01, 0x03, 0x05, 0x0D, 0x0F, 0x11, 0x17, 0x19, 0x13, 0x15};
        const uint16_t at = Ram16(kNext);
        if (at == Ram16(kSoundQueueEnd) || machine.Read8(0x61801F) != 0xFF) {
            return;
        }
        for (uint32_t n = 0; n < 12; n++) {
            machine.Write8(0x618000 + kPlaces[n], Ram8(kSoundQueue + at + n));
        }
        SetRam16(kNext, static_cast<uint16_t>((at + 0x10) & kSoundQueueMask));
        machine.Write8(0x61801F, 0);
    };
    c.difficulty = [](int level) { SetRam8(kDifficulty, static_cast<uint8_t>(level)); };
    c.speedSetting = [](int choice) { SetRam8(kSpeedSetting, static_cast<uint8_t>(choice ? choice - 1 : 3)); };
    c.speed = [] { return !Ram8(kTurboOn) ? 0 : Ram8(kTurbo) == 4 ? 2 : 1; };
    c.setSpeed = [](int speed) {
        SetRam8(kSpeedSetting, static_cast<uint8_t>(speed));
        SetRam8(kTurbo, speed == 0 ? 0 : speed == 1 ? 0x06 : 0x04);
        SetRam8(kTurboOn, speed != 0);
    };
    c.health = [](int player) { return Ram8(Player(player) + kCharacter + 1) * 0x1000 + static_cast<int16_t>(Ram16(Player(player) + kHealth)); };
    c.survival = c.crossFever = c.hiddenCharacters = true;
    TheGame().console = &g_console;
    TheGame().features.push_back({"console_menu", "Game", "Console menu",
                                  "The game as on a home console: Start puts a coin in and shows the title, Start again opens a menu "
                                  "(Arcade, Versus, Survival, Training, Cross Fever, Colour edit, Option), and Start in a fight pauses it.",
                                  kFeatureEnhanced});
}

} // namespace cps2recomp
