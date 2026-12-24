// Plays Lights Out on this computer (not the board), pressing the game's own
// buttons: every screen, the menu, moves taken back, puzzles of each level
// solved (worked out here, then pressed), high scores entered in every place
// of the table, and the save read back as if the game had been turned off and
// on. It saves a frame of each step to shots/ (run.sh), and stops on any
// undefined behaviour (UBSan), a sprite drawn out of shape, or anything drawn
// off the screen.
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <string>
#include <set>
#include <vector>
#include "CHGame.h"
#include "src/Game.h"
#include "src/utils/Palettes.h"
#include "src/utils/Utils.h"

// The library's own 5 x 7 font, so the text is as the board draws it.
#include "../../../../Library/Arduino15/packages/CHGame/hardware/ch32v/0.4.1/libraries/CHGfx/src/CHGfx_font.h"

HostChGame chgame;
uint32_t hostMicros = 0;
uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
int audio::sfxCount[16] = {}, audio::melodies = 0;
int save::stores = 0; uint8_t save::data[save::MAX_DATA]; bool save::have = false;
const uint16_t *pal::current = nullptr;
int fx::shakes = 0;

static Game *game;
static GameCookie *cookie;

static void fail(const char *what) { fprintf(stderr, "FAILED at frame %u: %s\n", chgame.frameCount, what); exit(1); }
static void expect(bool ok, const char *what) { if (!ok) fail(what); }

// --- the framebuffer --------------------------------------------------------------

static int clipX0 = 0, clipY0 = 0, clipX1 = GFX_W, clipY1 = GFX_H;
static long offScreen = 0;
void gfx_setClip(int x, int y, int w, int h) {     // kept to the screen, as the library's is
    clipX0 = x < 0 ? 0 : x; clipY0 = y < 0 ? 0 : y;
    clipX1 = x + w > GFX_W ? GFX_W : x + w; clipY1 = y + h > GFX_H ? GFX_H : y + h;
}
void gfx_resetClip() { gfx_setClip(0, 0, GFX_W, GFX_H); }

void gfx_pixel(int x, int y, uint8_t c) {
    if (c > 15) { fprintf(stderr, "bad colour %d\n", c); abort(); }
    if (c == 15) { fprintf(stderr, "drew the clear colour (15) at %d, %d\n", x, y); abort(); }
    if (x < clipX0 || y < clipY0 || x >= clipX1 || y >= clipY1) return;
    if (x < 0 || y < 0 || x >= GFX_W || y >= GFX_H) { offScreen++; return; }
    uint8_t &b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
    b = (x & 1) ? (b & 0x0F) | (c << 4) : (b & 0xF0) | c;
}
static uint8_t px(int x, int y) { uint8_t b = gfx_fb[y * GFX_FB_STRIDE + x / 2]; return (x & 1) ? b >> 4 : b & 15; }
uint8_t gfx_getPixel(int x, int y) { return px(x, y); }
void gfx_line(int x0, int y0, int x1, int y1, uint8_t c) {
    int n = std::max(abs(x1 - x0), abs(y1 - y0));
    for (int i = 0; i <= n; i++) gfx_pixel(n ? x0 + (x1 - x0) * i / n : x0, n ? y0 + (y1 - y0) * i / n : y0, c);
}
void gfx_clear(uint8_t c) { for (int y = 0; y < GFX_H; y++) for (int x = 0; x < GFX_W; x++) gfx_pixel(x, y, c); }
void gfx_fillRect(int x, int y, int w, int h, uint8_t c) { for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) gfx_pixel(x + i, y + j, c); }
void gfx_hline(int x, int y, int w, uint8_t c) { gfx_fillRect(x, y, w, 1, c); }
void gfx_vline(int x, int y, int h, uint8_t c) { gfx_fillRect(x, y, 1, h, c); }
void gfx_rect(int x, int y, int w, int h, uint8_t c) {
    gfx_hline(x, y, w, c); gfx_hline(x, y + h - 1, w, c); gfx_vline(x, y, h, c); gfx_vline(x + w - 1, y, h, c);
}
void gfx_text(int x, int y, const char *s, uint8_t c) {
    for (; *s; s++, x += 6) {
        if (*s < 32 || *s > 126) continue;
        const uint8_t *g = &chgfx_font5x7[(*s - 32) * 5];
        for (int i = 0; i < 5; i++) for (int j = 0; j < 8; j++) if (g[i] >> j & 1) gfx_pixel(x + i, y + j, c);
    }
}
void sprite4(const uint8_t *spr, int x, int y, const uint8_t *remap, int, uint8_t flip) {
    if (!spr) fail("a null sprite");
    int w = spr[0], h = spr[1]; const uint8_t *p = spr + 2;
    for (int r = 0; r < h; r++) {
        int runs = *p++, col = 0;
        for (int k = 0; k < runs; k++) {
            uint8_t b = *p++; int len = (b >> 4) + 1, c = b & 15;
            if (c != 15) for (int i = 0; i < len; i++) {
                int xx = (flip & SPR_FLIP_H) ? x + w - 1 - (col + i) : x + col + i;
                gfx_pixel(xx, y + r, remap ? remap[c] : c);
            }
            col += len;
        }
        if (col > w) { fprintf(stderr, "sprite row %d is %d wide, not %d\n", r, col, w); abort(); }
    }
}

static std::string shotDir = "shots";
static std::set<std::string> taken;
static void shot(const std::string &name) {
    if (!taken.insert(name).second) return;
    std::string path = shotDir + "/" + name + ".ppm";
    FILE *f = fopen(path.c_str(), "wb"); fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        uint16_t c = pal::current[px(x, y)];
        uint8_t rgb[3] = { (uint8_t)((c >> 8 & 15) * 17), (uint8_t)((c >> 4 & 15) * 17), (uint8_t)((c & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
    printf("  frame %7u  %s\n", chgame.frameCount, name.c_str());
}

// --- a frame, as LightsOut_CH.ino's loop() runs it --------------------------------

static void frame(uint8_t buttons = 0) {
    chgame.setButtons(buttons);
    cookie->flush();
    game->loop();
    chgame.frameCount++;
    hostMicros += 33337;
    if (offScreen) fail("drew off the screen");
}
static void press(uint8_t b) { frame(b); frame(0); }
static void wait(int n) { while (n-- > 0) frame(0); }
static const PlayGameState &play() { return game->getPlayGameState(); }
static GameStateType state() { return game->getState(); }

static void moveTo(uint8_t x, uint8_t y) {
    while (play().getCursor().X != x) press(play().getCursor().X < x ? RIGHT_BUTTON : LEFT_BUTTON);
    while (play().getCursor().Y != y) press(play().getCursor().Y < y ? DOWN_BUTTON : UP_BUTTON);
}

// The lights to press: the board as linear equations over 0 and 1, reduced.
static std::vector<int> solution(int n) {
    int N = n * n;
    std::vector<std::vector<uint8_t>> m(N, std::vector<uint8_t>(N + 1, 0));
    for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) {
        auto &r = m[y * n + x];
        r[y * n + x] = 1;
        if (x) r[y * n + x - 1] = 1;
        if (x < n - 1) r[y * n + x + 1] = 1;
        if (y) r[(y - 1) * n + x] = 1;
        if (y < n - 1) r[(y + 1) * n + x] = 1;
        r[N] = play().isLit(x, y);
    }
    std::vector<int> pivot; int row = 0;
    for (int c = 0; c < N && row < N; c++) {
        int p = row; while (p < N && !m[p][c]) p++;
        if (p == N) continue;
        std::swap(m[p], m[row]);
        for (int r = 0; r < N; r++) if (r != row && m[r][c]) for (int k = c; k <= N; k++) m[r][k] ^= m[row][k];
        pivot.push_back(c); row++;
    }
    for (int r = row; r < N; r++) expect(!m[r][N], "a puzzle that cannot be solved");
    std::vector<int> out;
    for (int r = 0; r < row; r++) if (m[r][N]) out.push_back(pivot[r]);
    return out;
}

// Solves the puzzle showing; returns the moves it took.
static int solve(int n) {
    auto cells = solution(n);
    expect(!cells.empty() && !play().isComplete(), "a puzzle already solved");
    // Not first the light just pressed: that would take its move back.
    if (play().getMoves() > 0 && cells.size() > 1 && cells[0] == play().getCursor().Y * n + play().getCursor().X) std::swap(cells.front(), cells.back());
    int before = play().getMoves();
    for (int c : cells) { moveTo(c % n, c / n); expect(!play().isComplete(), "solved too soon"); press(A_BUTTON); }
    expect(play().isComplete(), "the solution did not solve it");
    expect(play().getMoves() == before + (int)cells.size(), "the moves were not counted");
    return play().getMoves();
}

static void start() {
    static Game g; static GameCookie c;
    g = Game(); memset((void *)&c, 0xA5, sizeof c); game = &g; cookie = &c;
    pal::init(Palettes::Splash);
    cookie->load();
    game->setup(cookie);
}

static void enter(int a, int b, int c) {        // initials, from _ _ _
    int l[3] = { a, b, c };
    for (int i = 0; i < 3; i++) { for (int k = 0; k < l[i]; k++) press(UP_BUTTON); if (i < 2) press(RIGHT_BUTTON); }
}

int main(int argc, char **argv) {

    if (argc > 1) shotDir = argv[1];
    start();

    printf("The splash and the title:\n");
    press(A_BUTTON); expect(state() == GameStateType::SplashScreen, "the splash was skipped at once");
    wait(20); shot("01_Splash");
    expect(audio::melodies == 1, "no theme");
    for (int i = 0; i < 48; i++) frame(0);
    press(A_BUTTON); wait(1);
    expect(state() == GameStateType::TitleScreen && !memcmp(pal::current, Palettes::Game, sizeof Palettes::Game), "A did not leave the splash");
    shot("02_Title_Dark"); wait(40);
    shot("02_Title");
    while (!(audio::sfxCount[3] == 1)) fail("the spotlight made no sound");
    int beam = 0, least = 1 << 20, most = 0;            // dust hides a little of the beam, more or less of it
    for (int i = 0; i < 300; i++) {                     // through a flicker
        frame(0);
        beam = 0; for (uint8_t b : gfx_fb) beam += ((b & 15) == Colour::Beam) + ((b >> 4) == Colour::Beam);
        if (beam == 0) continue;                        // the spotlight is off
        if (beam < least) least = beam;
        if (beam > most) most = beam;
    }
    printf("  dust: up to %d motes more at one time than another\n", most - least);
    expect(most - least >= 4, "no dust in the beam");
    press(UP_BUTTON); expect(cookie->level == 0, "up from easy");
    press(DOWN_BUTTON); shot("03_Title_Normal");
    press(DOWN_BUTTON); expect(cookie->level == 2, "down to hard");
    shot("04_Title_Hard");
    press(B_BUTTON); wait(1); expect(state() == GameStateType::HighScore, "B did not show the high scores");
    shot("05_HighScore");
    {   // Left and right: hard, normal, easy and back, stopping at each end.
        auto screen = [] { return std::vector<uint8_t>(std::begin(gfx_fb), std::end(gfx_fb)); };
        auto hard = screen();
        press(RIGHT_BUTTON); expect(screen() == hard, "right past hard");
        press(LEFT_BUTTON); auto normal = screen(); shot("06_HighScore_Normal"); expect(normal != hard, "left did not show normal");
        press(LEFT_BUTTON); auto easy = screen(); shot("06_HighScore_Easy"); expect(easy != normal && easy != hard, "left did not show easy");
        press(LEFT_BUTTON); expect(screen() == easy, "left past easy");
        press(RIGHT_BUTTON); expect(screen() == normal, "right did not show normal");
        expect(cookie->level == 2, "looking at the scores changed the level");
        press(A_BUTTON); wait(1); expect(state() == GameStateType::TitleScreen, "A did not leave the high scores");
        // Scores, the last of the title's choices.
        press(DOWN_BUTTON); press(DOWN_BUTTON); wait(40); shot("04b_Title_Scores");
        expect(cookie->level == 2, "scores changed the level");
        press(A_BUTTON); wait(1); expect(state() == GameStateType::HighScore, "A on scores did not show them");
        expect(screen() == easy, "scores did not start at easy");
        press(B_BUTTON); wait(1); expect(state() == GameStateType::TitleScreen, "B did not leave the high scores");
        press(UP_BUTTON); expect(cookie->level == 2, "up from scores");
    }
    press(UP_BUTTON); press(UP_BUTTON);

    const uint8_t sizes[3] = { 5, 7, 9 };
    const char *names[3] = { "Easy", "Normal", "Hard" };

    for (int level = 0; level < 3; level++) {

        int n = sizes[level];
        std::string s = names[level];
        printf("%s, %d x %d:\n", names[level], n, n);
        press(A_BUTTON); wait(1);
        expect(state() == GameStateType::PlayGame, "A did not start a game");
        wait(4); shot("1" + std::to_string(level) + "_Play_" + s + "_Appearing"); wait(30);
        shot("1" + std::to_string(level) + "_Play_" + s);
        moveTo(2, 2);
        expect(play().isOutlineOn(), "the outlines did not show when the hand moved");
        shot("1" + std::to_string(level) + "_Play_" + s + "_Outline");
        {   // One line round the whole cross: joined where the arms meet, and nothing between the keys inside it.
            int size = Layout::CellSize[level], pitch = size + Layout::CellGap;
            int x0 = Layout::BoardX[level] + 2 * pitch, y0 = Layout::BoardY[level] + 2 * pitch;
            uint8_t c = px(x0 - 1, y0 - 1);
            expect(c == Colour::Outline, "the outline is not joined at the corner");
            for (int i = 0; i < size; i++) {
                expect(px(x0 + i, y0 - 1) != c && px(x0 + i, y0 - 2) != c && px(x0 - 1, y0 + i) != c && px(x0 - 2, y0 + i) != c, "a line across the inside of the outline");
                expect(px(x0 + i, y0 - pitch - 1) == c && px(x0 - pitch - 1, y0 + i) == c && px(x0 - 1, y0 - pitch + i) == c && px(x0 - pitch + i, y0 - 1) == c, "a gap in the outline");
            }
        }
        { int on = 0; for (int i = 0; i < 17; i++) { wait(1); on += play().isOutlineOn(); } expect(on == Constants::OutlineOn, "the outlines do not flash"); }
        press(A_BUTTON); wait(2); shot("1" + std::to_string(level) + "_Play_" + s + "_Sparks");
        press(A_BUTTON); moveTo(0, 0);

        // To every corner and past it, and every press checked against the rule.
        for (int i = 0; i <= n; i++) press(RIGHT_BUTTON);
        for (int i = 0; i <= n; i++) press(DOWN_BUTTON);
        expect(play().getCursor().X == n - 1 && play().getCursor().Y == n - 1, "the hand did not stop at the corner");
        shot("1" + std::to_string(level) + "_Play_" + s + "_Corner");
        auto was = [&] { std::vector<bool> v; for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) v.push_back(play().isLit(x, y)); return v; };
        auto first = was();
        for (int cy = 0; cy < n; cy++) for (int cx = 0; cx < n; cx++) {
            moveTo(cx, cy);
            auto a = was(); int moves = play().getMoves();
            press(A_BUTTON);
            auto b = was();
            if (play().isComplete()) fail("solved by chance: change the seed");
            for (int y = 0; y < n; y++) for (int x = 0; x < n; x++)
                expect((a[y * n + x] != b[y * n + x]) == (abs(x - cx) + abs(y - cy) <= 1), "the wrong lights changed");
            expect(play().getMoves() == moves + 1, "a move was not counted");
            press(A_BUTTON);
            expect(was() == a && play().getMoves() == moves, "pressing it again did not take the move back");
        }

        // The menu: reset after a move, then the same light again (the
        // original took a move from none here).
        press(LEFT_BUTTON); moveTo(0, n - 1); shot("1" + std::to_string(level) + "_Play_" + s + "_Outline_Corner");
        moveTo(1, 1); press(A_BUTTON);
        press(START_BUTTON); shot("2" + std::to_string(level) + "_Menu_" + s);
        press(DOWN_BUTTON); shot("23_Menu_Reset"); press(A_BUTTON);
        expect(was() == first && play().getMoves() == 0, "Reset did not put the puzzle back");
        press(B_BUTTON); press(A_BUTTON);
        expect(play().getMoves() == 1, "a move after Reset was not counted as the first");
        press(START_BUTTON); press(UP_BUTTON); press(A_BUTTON); press(SELECT_BUTTON);
        expect(was() != first && play().getMoves() == 0, "New Game did not make a new puzzle");
        
        // Hints, followed to the end: each is one fewer than the last, so the fewest presses.
        press(START_BUTTON); press(DOWN_BUTTON); press(DOWN_BUTTON); shot("25_Menu_Hint"); press(SELECT_BUTTON);
        {
            int left = play().movesLeft(), presses = left;
            expect(left > 0 && left <= (int)solution(n).size(), "the hint's solution is longer than ours");
            moveTo(2, 2); wait(20);             // the puzzle has all appeared
            while (left > 1) {
                int moves = play().getMoves();
                press(START_BUTTON); press(A_BUTTON);
                expect(play().getMoves() == moves + Constants::HintCost && play().getHint().X < n, "no hint");
                while (play().isOutlineOn()) wait(1);
                {
                    Point h = play().getHint(); int size = Layout::CellSize[level], pitch = size + Layout::CellGap;
                    int left = Layout::BoardX[level] + h.X * pitch - 1, top = Layout::BoardY[level] + h.Y * pitch - 1, red = 0;
                    for (int i = 1; i <= size; i++)
                        red += (px(left + i, top) == Colour::Hint) + (px(left + i, top + size + 1) == Colour::Hint) + (px(left, top + i) == Colour::Hint) + (px(left + size + 1, top + i) == Colour::Hint);
                    expect(red >= size * 2, "the hint is not outlined in red");      // the hand can hide some of it
                }
                shot("26_Hint_" + s);
                moveTo(play().getHint().X, play().getHint().Y); frame(A_BUTTON);
                shot("27_KeyDown_" + s); frame(0);
                expect(play().getHint().X == Point::None && play().movesLeft() == --left, "the hint did not help");
            }
            printf("  solved by hints, all but the last of %d presses\n", presses);
        }
        press(START_BUTTON); press(DOWN_BUTTON); shot("24_Menu_MainMenu"); press(A_BUTTON); wait(1);
        expect(state() == GameStateType::TitleScreen, "Main Menu did not leave");

        // Solve six: each score is put in its place in the table.
        for (int g = 0; g < 6; g++) {
            press(A_BUTTON); wait(1);
            if (g == 0) {                       // spoil the first, so a later one beats it
                for (int i = 0; i < 6; i++) { moveTo(i % 2, 0); press(A_BUTTON); }
            }
            uint16_t old[5]; memcpy(old, cookie->moves[level], sizeof old);
            int tunes = audio::melodies;
            int moves = solve(n);
            expect(audio::melodies == tunes + 1, "no tune for solving it");
            if (g == 1) {
                int fw = audio::sfxCount[2];
                std::string w = "3" + std::to_string(level) + "_Solved_" + s;
                wait(1); shot(w + "_a"); wait(6); shot(w + "_b"); wait(12); shot(w + "_c"); wait(20); shot(w + "_d");
                wait(300); shot(w + "_e");
                expect(audio::sfxCount[2] > fw, "no fireworks");
            }
            expect(fx::shakes > 0, "no shake");
            press(A_BUTTON); wait(1);
            expect(state() == GameStateType::HighScore, "A did not go on to the high scores");
            int place = 0; while (place < 5 && moves > old[place]) place++;
            expect(cookie->getLastMovesIndex() == (place < 5 ? place : Constants::NoScore), "the score is in the wrong place");
            if (place < 5) {
                for (int i = 0; i < 5; i++)
                    expect(cookie->moves[level][i] == (i < place ? old[i] : i == place ? moves : old[i - 1]), "the table is out of order");
                press(A_BUTTON); expect(cookie->getLastMovesIndex() == place, "left with no initials");
                while (chgame.frameCount % 32 != 20) wait(1);
                shot("40_Enter_Initials");
                press(DOWN_BUTTON); expect(cookie->initials[level][place][0] == Constants::FontLast, "down from _");
                press(UP_BUTTON);   expect(cookie->initials[level][place][0] == 0, "up to _");
                enter(1 + g, 27 + g, 26);
                while (chgame.frameCount % 32 != 20) wait(1);
                wait(64); while (chgame.frameCount % 32 != 20) wait(1);
                shot("41_Entered_Initials");
                int stores = save::stores;
                press(A_BUTTON); wait(1);
                expect(save::stores == stores + 1, "the score was not saved");
                shot("41b_Entered_Bang");
                expect(cookie->initials[level][place][1] == 27 + g, "the initials are not in the table");
            }
            shot("42_HighScore_" + s);
            press(A_BUTTON); wait(1);
            expect(state() == GameStateType::TitleScreen, "A did not leave the high scores");
        }
        press(DOWN_BUTTON);
    }

    printf("New puzzles, each checked to be solvable:\n");
    for (int level = 0; level < 3; level++) {
        while (cookie->level > level) press(UP_BUTTON);
        while (cookie->level < level) press(DOWN_BUTTON);
        press(A_BUTTON); wait(1);
        press(START_BUTTON);
        std::set<std::vector<int>> seen;
        for (int i = 0; i < 300; i++) { auto s = solution(sizes[level]); expect(!s.empty(), "a puzzle already solved"); seen.insert(s); press(A_BUTTON); }
        printf("  %s: %zu different of 300\n", names[level], seen.size());
        expect(seen.size() > 280, "the puzzles repeat");
        press(DOWN_BUTTON); press(DOWN_BUTTON); press(DOWN_BUTTON); press(A_BUTTON); wait(1);
        expect(state() == GameStateType::TitleScreen, "Main Menu did not leave");
    }

    printf("Turned off and on:\n");
    GameCookie before = *cookie; int stores = save::stores;
    start(); wait(2);
    expect(save::stores == stores, "the save was written again on loading");
    expect(!memcmp(before.moves, cookie->moves, sizeof before.moves) && !memcmp(before.initials, cookie->initials, sizeof before.initials), "the scores were not saved");

    printf("All done: %u frames, %d saves.\n", chgame.frameCount, save::stores);
    return 0;

}
