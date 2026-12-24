#pragma once
// Host stand-ins for the parts of CHGame and CHGfx LightsOut uses: enough to
// run it on a Mac and see its frames (run.sh).
#include "Arduino.h"

#define A_BUTTON      (1u << 0)
#define B_BUTTON      (1u << 1)
#define UP_BUTTON     (1u << 2)
#define DOWN_BUTTON   (1u << 3)
#define LEFT_BUTTON   (1u << 4)
#define RIGHT_BUTTON  (1u << 5)
#define START_BUTTON  (1u << 6)
#define SELECT_BUTTON (1u << 7)

struct HostChGame {
    uint32_t frameCount = 0;
    uint8_t now = 0, prev = 0;
    uint16_t held[8] = {};
    void setButtons(uint8_t b) {        // as pollButtons(): how long each has been held
        prev = now; now = b;
        for (int i = 0; i < 8; i++) held[i] = (b & (1u << i)) ? (uint16_t)(held[i] + 1) : 0;
    }
    bool pressed(uint8_t b) const     { return (now & b) == b; }
    bool justPressed(uint8_t b) const { return (now & ~prev & b) != 0; }
    bool repeat(uint8_t b, uint8_t delay = 18, uint8_t rate = 5) const {
        for (int i = 0; i < 8; i++) {
            if (!(b & (1u << i))) continue;
            uint16_t h = held[i];
            if (h == 1) return true;
            if (h > delay && ((h - delay) % rate) == 0) return true;
        }
        return false;
    }
};
extern HostChGame chgame;

#define GFX_W 128
#define GFX_H 128
#define GFX_FB_STRIDE (GFX_W / 2)
extern uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
void gfx_clear(uint8_t c);
void gfx_pixel(int x, int y, uint8_t c);
void gfx_hline(int x, int y, int w, uint8_t c);
void gfx_vline(int x, int y, int h, uint8_t c);
void gfx_fillRect(int x, int y, int w, int h, uint8_t c);
void gfx_rect(int x, int y, int w, int h, uint8_t c);
void gfx_setClip(int x, int y, int w, int h);
void gfx_resetClip();
void gfx_text(int x, int y, const char *s, uint8_t c);
enum : uint8_t { SPR_FLIP_V = 1, SPR_FLIP_H = 2 };
void sprite4(const uint8_t *data, int x, int y, const uint8_t *remap = nullptr, int scale = 256, uint8_t flip = 0);

namespace audio {
    struct Step { uint8_t hz, endHz, ms; };
    struct Effect { const Step *steps; uint8_t n, flags; };
    struct Melody { const uint8_t *notes; uint8_t count, unitMs, gapMs; };
    enum : uint8_t { SOFT = 0x10, GLIDE = 0x20 };
    extern int sfxCount[16], melodies;
    inline void begin(const Effect *, uint8_t, bool = true) {}
    inline void sfx(uint8_t id) { sfxCount[id & 15]++; }
    template <class E> inline void sfx(E e) { sfx((uint8_t)e); }
    inline void melody(const Melody &, bool = true) { melodies++; }
    inline void update() {}
}
#define AUDIO_STEP(hz, end, ms) { (uint8_t)(((hz) + 10) / 20), (uint8_t)(((end) + 10) / 20), (uint8_t)(((ms) + 1) / 2) }
#define AUDIO_REST(ms) { 0, 0, (uint8_t)(((ms) + 1) / 2) }
#define AUDIO_STEPS(name) static const audio::Step name[]
#define AUDIO_EFFECT(steps, flags) { steps, (uint8_t)(sizeof(steps) / sizeof((steps)[0])), (uint8_t)(flags) }

namespace save {
    constexpr uint16_t MAX_DATA = 256 - 12;
    constexpr uint32_t magic(const char (&s)[5]) { return (uint32_t)s[0] | ((uint32_t)s[1] << 8) | ((uint32_t)s[2] << 16) | ((uint32_t)s[3] << 24); }
    extern int stores; extern uint8_t data[MAX_DATA]; extern bool have;
    template <class T> bool load(uint32_t, uint8_t, T &t) { static_assert(sizeof(T) <= MAX_DATA, "save"); if (!have) return false; memcpy((void *)&t, data, sizeof t); return true; }
    template <class T> bool store(uint32_t, uint8_t, const T &t) { stores++; memcpy(data, (const void *)&t, sizeof t); have = true; return true; }
}
namespace pal {
    extern const uint16_t *current;
    inline void init(const uint16_t *p) { current = p; }
    inline void setCycling(bool) {}
}
