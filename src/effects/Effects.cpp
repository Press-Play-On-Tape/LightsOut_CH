#include "Effects.h"

#include <CHGame.h>
#include <CHGfx.h>
#include "../utils/Constants.h"
#include "../utils/Palettes.h"

namespace Effects {

    enum class Kind : uint8_t { Spark, Chunk, Confetti, Dust };

    struct Particle {               // positions and speeds in 1/32 of a pixel
        int16_t x, y;
        int16_t vx, vy;
        uint8_t life;               // frames left: 0 is a free one
        uint8_t look;               // colour | kind << 4
    };

    static Particle particles[MaxParticles];

    static const uint8_t Bright[] = { Colour::Red, Colour::Orange, Colour::Yellow, Colour::Blue, Colour::Pink, };

    // What each colour fades to as a particle dies.
    static const uint8_t Fade[16] = {
        Colour::Black, Colour::Navy, Colour::Burgundy, Colour::Beam, Colour::Burgundy, Colour::DarkGrey, Colour::DarkGrey, Colour::LightGrey,
        Colour::Burgundy, Colour::Amber, Colour::Orange, Colour::Amber, Colour::Navy, Colour::Yellow, Colour::Burgundy, Colour::Black,
    };

    uint8_t brightColour(uint8_t i) { return Bright[i % sizeof(Bright)]; }

    static void add(int16_t x, int16_t y, int16_t vx, int16_t vy, uint8_t life, uint8_t colour, Kind kind) {

        for (Particle &p : particles) {

            if (p.life == 0) {

                p.x = x * 32;
                p.y = y * 32;
                p.vx = vx;
                p.vy = vy;
                p.life = life;
                p.look = colour | (static_cast<uint8_t>(kind) << 4);
                return;

            }

        }

    }

    void clear() {

        for (Particle &p : particles) p.life = 0;

    }

    void sparks(int16_t x, int16_t y, uint8_t count, uint8_t colour) {

        for (uint8_t i = 0; i < count; i++) {
            add(x + fx::rndRange(-3, 4), y, fx::rndRange(-76, 77), fx::rndRange(-100, -24), fx::rndRange(12, 25), i % 3 == 0 ? Colour::White : colour, Kind::Spark);
        }

    }

    void embers(int16_t x, int16_t y, uint8_t count, uint8_t colour) {

        for (uint8_t i = 0; i < count; i++) {
            add(x + fx::rndRange(-4, 5), y, fx::rndRange(-20, 21), fx::rndRange(-24, 6), fx::rndRange(10, 20), colour, Kind::Spark);
        }

    }

    void explosion(int16_t x, int16_t y, uint8_t count) {

        for (uint8_t i = 0; i < count; i++) {

            int angle = fx::rndRange(0, 256);
            int speed = fx::rndRange(40, 200);
            add(x, y, (fx::icos(angle) * speed) / 256, (fx::isin(angle) * speed) / 256 - 18, fx::rndRange(22, 48), brightColour(i), i % 2 ? Kind::Chunk : Kind::Spark);

        }

    }

    void firework(int16_t x, int16_t y, uint8_t colour) {

        for (uint8_t i = 0; i < 18; i++) {

            int angle = i * 14;
            int speed = i % 2 ? 84 : 52;
            add(x, y, (fx::icos(angle) * speed) / 256, (fx::isin(angle) * speed) / 256 - 12, fx::rndRange(22, 36), i % 2 ? colour : Colour::White, Kind::Spark);

        }

    }

    void confetti() {

        add(fx::rndRange(0, Layout::Screen), -2, fx::rndRange(-8, 9), fx::rndRange(18, 40), 200, brightColour(fx::rndRange(0, sizeof(Bright))), Kind::Confetti);

    }

    void dust() {

        // Somewhere the last frame, still in the buffer, shows open beam.

        int16_t x, y;
        uint8_t tries = 8;
        do {
            x = fx::rndRange(12, 116);
            y = fx::rndRange(4, 100);
        } while (gfx_getPixel(x, y) != Colour::Beam && --tries);

        if (tries == 0) return;

        add(x, y, fx::rndRange(-5, 6), fx::rndRange(-9, -2), fx::rndRange(40, 90), Colour::Yellow, Kind::Dust);

    }

    void update() {

        for (Particle &p : particles) {

            if (p.life == 0) continue;

            p.life--;
            p.x += p.vx;
            p.y += p.vy;

            Kind kind = static_cast<Kind>(p.look >> 4);

            if (kind == Kind::Spark || kind == Kind::Chunk) {

                if (p.vy < 120) p.vy += 4;          // gravity
                p.vx -= p.vx / 16;                  // and air

            }

            if (p.y > Layout::Screen * 32) p.life = 0;

        }

    }

    void render() {

        for (const Particle &p : particles) {

            if (p.life == 0) continue;

            int16_t x = p.x >> 5;
            int16_t y = p.y >> 5;
            uint8_t colour = p.look & 15;

            switch (static_cast<Kind>(p.look >> 4)) {

                case Kind::Spark:                   // a pixel and its tail
                    gfx_line((p.x - p.vx) >> 5, (p.y - p.vy) >> 5, x, y, Fade[colour]);
                    gfx_pixel(x, y, p.life < 6 ? Fade[colour] : colour);
                    break;

                case Kind::Chunk:
                    if (p.life < 6) gfx_pixel(x, y, Fade[colour]);
                    else            gfx_fillRect(x, y, 2, 2, colour);
                    break;

                case Kind::Confetti: {              // it turns over as it falls, and sways
                    uint8_t turn = (p.life >> 2) & 3;
                    if ((p.life >> 4) & 1) x++;
                    if (turn == 0)      gfx_hline(x, y, 3, colour);
                    else if (turn == 2) gfx_vline(x + 1, y, 3, Fade[colour]);
                    else                gfx_fillRect(x, y, 2, 2, colour);
                    break;
                }

                case Kind::Dust:                    // only where there is beam to light it
                    if (x >= 0 && y >= 0 && x < Layout::Screen && gfx_getPixel(x, y) == Colour::Beam && (p.life & 24)) gfx_pixel(x, y, colour);
                    break;

            }

        }

    }

}
