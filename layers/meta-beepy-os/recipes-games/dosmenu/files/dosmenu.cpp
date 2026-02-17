#include <SDL2/SDL.h>
#include <dirent.h>
#include <vector>
#include <string>
#include <algorithm>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
#include <cstring>

// ── 8x8 bitmap font (ASCII 32-126) ─────────────────────────────────────────
static const uint8_t font8x8[95][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // 32 (space)
    {0x18,0x3C,0x3C,0x18,0x18,0x00,0x18,0x00}, // 33 !
    {0x36,0x36,0x00,0x00,0x00,0x00,0x00,0x00}, // 34 "
    {0x36,0x36,0x7F,0x36,0x7F,0x36,0x36,0x00}, // 35 #
    {0x0C,0x3E,0x03,0x1E,0x30,0x1F,0x0C,0x00}, // 36 $
    {0x00,0x63,0x33,0x18,0x0C,0x66,0x63,0x00}, // 37 %
    {0x1C,0x36,0x1C,0x6E,0x3B,0x33,0x6E,0x00}, // 38 &
    {0x06,0x06,0x03,0x00,0x00,0x00,0x00,0x00}, // 39 '
    {0x18,0x0C,0x06,0x06,0x06,0x0C,0x18,0x00}, // 40 (
    {0x06,0x0C,0x18,0x18,0x18,0x0C,0x06,0x00}, // 41 )
    {0x00,0x66,0x3C,0xFF,0x3C,0x66,0x00,0x00}, // 42 *
    {0x00,0x0C,0x0C,0x3F,0x0C,0x0C,0x00,0x00}, // 43 +
    {0x00,0x00,0x00,0x00,0x00,0x0C,0x0C,0x06}, // 44 ,
    {0x00,0x00,0x00,0x3F,0x00,0x00,0x00,0x00}, // 45 -
    {0x00,0x00,0x00,0x00,0x00,0x0C,0x0C,0x00}, // 46 .
    {0x60,0x30,0x18,0x0C,0x06,0x03,0x01,0x00}, // 47 /
    {0x3E,0x63,0x73,0x7B,0x6F,0x67,0x3E,0x00}, // 48 0
    {0x0C,0x0E,0x0C,0x0C,0x0C,0x0C,0x3F,0x00}, // 49 1
    {0x1E,0x33,0x30,0x1C,0x06,0x33,0x3F,0x00}, // 50 2
    {0x1E,0x33,0x30,0x1C,0x30,0x33,0x1E,0x00}, // 51 3
    {0x38,0x3C,0x36,0x33,0x7F,0x30,0x78,0x00}, // 52 4
    {0x3F,0x03,0x1F,0x30,0x30,0x33,0x1E,0x00}, // 53 5
    {0x1C,0x06,0x03,0x1F,0x33,0x33,0x1E,0x00}, // 54 6
    {0x3F,0x33,0x30,0x18,0x0C,0x0C,0x0C,0x00}, // 55 7
    {0x1E,0x33,0x33,0x1E,0x33,0x33,0x1E,0x00}, // 56 8
    {0x1E,0x33,0x33,0x3E,0x30,0x18,0x0E,0x00}, // 57 9
    {0x00,0x0C,0x0C,0x00,0x00,0x0C,0x0C,0x00}, // 58 :
    {0x00,0x0C,0x0C,0x00,0x00,0x0C,0x0C,0x06}, // 59 ;
    {0x18,0x0C,0x06,0x03,0x06,0x0C,0x18,0x00}, // 60 <
    {0x00,0x00,0x3F,0x00,0x00,0x3F,0x00,0x00}, // 61 =
    {0x06,0x0C,0x18,0x30,0x18,0x0C,0x06,0x00}, // 62 >
    {0x1E,0x33,0x30,0x18,0x0C,0x00,0x0C,0x00}, // 63 ?
    {0x3E,0x63,0x7B,0x7B,0x7B,0x03,0x1E,0x00}, // 64 @
    {0x0C,0x1E,0x33,0x33,0x3F,0x33,0x33,0x00}, // 65 A
    {0x3F,0x66,0x66,0x3E,0x66,0x66,0x3F,0x00}, // 66 B
    {0x3C,0x66,0x03,0x03,0x03,0x66,0x3C,0x00}, // 67 C
    {0x1F,0x36,0x66,0x66,0x66,0x36,0x1F,0x00}, // 68 D
    {0x7F,0x46,0x16,0x1E,0x16,0x46,0x7F,0x00}, // 69 E
    {0x7F,0x46,0x16,0x1E,0x16,0x06,0x0F,0x00}, // 70 F
    {0x3C,0x66,0x03,0x03,0x73,0x66,0x7C,0x00}, // 71 G
    {0x33,0x33,0x33,0x3F,0x33,0x33,0x33,0x00}, // 72 H
    {0x1E,0x0C,0x0C,0x0C,0x0C,0x0C,0x1E,0x00}, // 73 I
    {0x78,0x30,0x30,0x30,0x33,0x33,0x1E,0x00}, // 74 J
    {0x67,0x66,0x36,0x1E,0x36,0x66,0x67,0x00}, // 75 K
    {0x0F,0x06,0x06,0x06,0x46,0x66,0x7F,0x00}, // 76 L
    {0x63,0x77,0x7F,0x7F,0x6B,0x63,0x63,0x00}, // 77 M
    {0x63,0x67,0x6F,0x7B,0x73,0x63,0x63,0x00}, // 78 N
    {0x1C,0x36,0x63,0x63,0x63,0x36,0x1C,0x00}, // 79 O
    {0x3F,0x66,0x66,0x3E,0x06,0x06,0x0F,0x00}, // 80 P
    {0x1E,0x33,0x33,0x33,0x3B,0x1E,0x38,0x00}, // 81 Q
    {0x3F,0x66,0x66,0x3E,0x36,0x66,0x67,0x00}, // 82 R
    {0x1E,0x33,0x07,0x0E,0x38,0x33,0x1E,0x00}, // 83 S
    {0x3F,0x2D,0x0C,0x0C,0x0C,0x0C,0x1E,0x00}, // 84 T
    {0x33,0x33,0x33,0x33,0x33,0x33,0x3F,0x00}, // 85 U
    {0x33,0x33,0x33,0x33,0x33,0x1E,0x0C,0x00}, // 86 V
    {0x63,0x63,0x63,0x6B,0x7F,0x77,0x63,0x00}, // 87 W
    {0x63,0x63,0x36,0x1C,0x1C,0x36,0x63,0x00}, // 88 X
    {0x33,0x33,0x33,0x1E,0x0C,0x0C,0x1E,0x00}, // 89 Y
    {0x7F,0x63,0x31,0x18,0x4C,0x66,0x7F,0x00}, // 90 Z
    {0x1E,0x06,0x06,0x06,0x06,0x06,0x1E,0x00}, // 91 [
    {0x03,0x06,0x0C,0x18,0x30,0x60,0x40,0x00}, // 92 backslash
    {0x1E,0x18,0x18,0x18,0x18,0x18,0x1E,0x00}, // 93 ]
    {0x08,0x1C,0x36,0x63,0x00,0x00,0x00,0x00}, // 94 ^
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xFF}, // 95 _
    {0x0C,0x0C,0x18,0x00,0x00,0x00,0x00,0x00}, // 96 `
    {0x00,0x00,0x1E,0x30,0x3E,0x33,0x6E,0x00}, // 97 a
    {0x07,0x06,0x06,0x3E,0x66,0x66,0x3B,0x00}, // 98 b
    {0x00,0x00,0x1E,0x33,0x03,0x33,0x1E,0x00}, // 99 c
    {0x38,0x30,0x30,0x3E,0x33,0x33,0x6E,0x00}, //100 d
    {0x00,0x00,0x1E,0x33,0x3F,0x03,0x1E,0x00}, //101 e
    {0x1C,0x36,0x06,0x0F,0x06,0x06,0x0F,0x00}, //102 f
    {0x00,0x00,0x6E,0x33,0x33,0x3E,0x30,0x1F}, //103 g
    {0x07,0x06,0x36,0x6E,0x66,0x66,0x67,0x00}, //104 h
    {0x0C,0x00,0x0E,0x0C,0x0C,0x0C,0x1E,0x00}, //105 i
    {0x30,0x00,0x30,0x30,0x30,0x33,0x33,0x1E}, //106 j
    {0x07,0x06,0x66,0x36,0x1E,0x36,0x67,0x00}, //107 k
    {0x0E,0x0C,0x0C,0x0C,0x0C,0x0C,0x1E,0x00}, //108 l
    {0x00,0x00,0x33,0x7F,0x7F,0x6B,0x63,0x00}, //109 m
    {0x00,0x00,0x1F,0x33,0x33,0x33,0x33,0x00}, //110 n
    {0x00,0x00,0x1E,0x33,0x33,0x33,0x1E,0x00}, //111 o
    {0x00,0x00,0x3B,0x66,0x66,0x3E,0x06,0x0F}, //112 p
    {0x00,0x00,0x6E,0x33,0x33,0x3E,0x30,0x78}, //113 q
    {0x00,0x00,0x3B,0x6E,0x66,0x06,0x0F,0x00}, //114 r
    {0x00,0x00,0x3E,0x03,0x1E,0x30,0x1F,0x00}, //115 s
    {0x08,0x0C,0x3E,0x0C,0x0C,0x2C,0x18,0x00}, //116 t
    {0x00,0x00,0x33,0x33,0x33,0x33,0x6E,0x00}, //117 u
    {0x00,0x00,0x33,0x33,0x33,0x1E,0x0C,0x00}, //118 v
    {0x00,0x00,0x63,0x6B,0x7F,0x7F,0x36,0x00}, //119 w
    {0x00,0x00,0x63,0x36,0x1C,0x36,0x63,0x00}, //120 x
    {0x00,0x00,0x33,0x33,0x33,0x3E,0x30,0x1F}, //121 y
    {0x00,0x00,0x3F,0x19,0x0C,0x26,0x3F,0x00}, //122 z
    {0x38,0x0C,0x0C,0x07,0x0C,0x0C,0x38,0x00}, //123 {
    {0x18,0x18,0x18,0x00,0x18,0x18,0x18,0x00}, //124 |
    {0x07,0x0C,0x0C,0x38,0x0C,0x0C,0x07,0x00}, //125 }
    {0x6E,0x3B,0x00,0x00,0x00,0x00,0x00,0x00}, //126 ~
};

// ── colors ──────────────────────────────────────────────────────────────────
struct Color { uint8_t r, g, b; };

static const Color COL_BG        = {  0,   0, 100};  // dark blue background
static const Color COL_BORDER    = {  0, 170, 170};  // cyan border
static const Color COL_TITLE     = {255, 255,  85};  // yellow title
static const Color COL_TEXT      = {170, 170, 170};  // light gray text
static const Color COL_TEXT_SEL  = {255, 255, 255};  // white selected text
static const Color COL_SEL_BG   = {  0,  80, 120};  // dark teal selection bar
static const Color COL_ARROW    = { 85, 255,  85};  // bright green arrow
static const Color COL_FOOTER   = {100, 100, 130};  // muted footer text
static const Color COL_SHADOW   = {  0,   0,  50};  // shadow
static const Color COL_EMPTY    = {120, 120, 140};  // dimmed hint text
static const Color COL_HEADER_BG= {  0,  50,  80};  // header stripe bg

// ── drawing helpers ─────────────────────────────────────────────────────────
static void set_color(SDL_Renderer* r, Color c)
{
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
}

static void draw_char(SDL_Renderer* r, int x, int y, char ch, int scale)
{
    int idx = ch - 32;
    if (idx < 0 || idx >= 95) idx = '?' - 32;
    const uint8_t* glyph = font8x8[idx];
    for (int row = 0; row < 8; row++) {
        uint8_t bits = glyph[row];
        for (int col = 0; col < 8; col++) {
            if (bits & (1 << col)) {
                SDL_Rect px = {x + col * scale, y + row * scale, scale, scale};
                SDL_RenderFillRect(r, &px);
            }
        }
    }
}

static void draw_text(SDL_Renderer* r, int x, int y, const char* text, int scale = 1)
{
    for (const char* p = text; *p; p++) {
        draw_char(r, x, y, *p, scale);
        x += 8 * scale;
    }
}

static int text_width(const char* text, int scale = 1)
{
    return (int)strlen(text) * 8 * scale;
}

static void draw_text_centered(SDL_Renderer* r, int cx, int y,
                                const char* text, int scale = 1)
{
    draw_text(r, cx - text_width(text, scale) / 2, y, text, scale);
}

// horizontal line made of a repeated character pattern
static void draw_hline(SDL_Renderer* r, int x1, int x2, int y, int thick = 1)
{
    SDL_Rect rc = {x1, y, x2 - x1, thick};
    SDL_RenderFillRect(r, &rc);
}

// box frame
static void draw_box(SDL_Renderer* r, int x, int y, int w, int h, int thick = 1)
{
    // top
    SDL_Rect top = {x, y, w, thick};
    SDL_RenderFillRect(r, &top);
    // bottom
    SDL_Rect bot = {x, y + h - thick, w, thick};
    SDL_RenderFillRect(r, &bot);
    // left
    SDL_Rect lft = {x, y, thick, h};
    SDL_RenderFillRect(r, &lft);
    // right
    SDL_Rect rgt = {x + w - thick, y, thick, h};
    SDL_RenderFillRect(r, &rgt);
}

// ── game scanning ───────────────────────────────────────────────────────────
static std::vector<std::string> scan_games()
{
    std::vector<std::string> list;
    DIR* d = opendir("/data/roms/dos");
    if (!d) return list;

    struct dirent* ent;
    while ((ent = readdir(d))) {
        if (ent->d_type == DT_DIR) {
            std::string name = ent->d_name;
            if (name != "." && name != "..")
                list.push_back(name);
        }
    }
    closedir(d);
    std::sort(list.begin(), list.end());
    return list;
}

static void launch_game(const std::string& game)
{
    pid_t p = fork();
    if (p == 0) {
        execlp("dosbox-x", "dosbox-x",
               "-conf", "/etc/dosbox/dosbox.conf",
               ("/data/roms/dos/" + game).c_str(),
               nullptr);
        _exit(1);
    }
    waitpid(p, nullptr, 0);
}

// ── layout constants ────────────────────────────────────────────────────────
static const int W = 400;
static const int H = 320;
static const int MARGIN       = 8;
static const int TITLE_Y      = 10;
static const int TITLE_SCALE  = 2;   // 16px tall title
static const int HEADER_H     = 34;
static const int LIST_TOP     = HEADER_H + 6;
static const int ITEM_H       = 14;  // height per list entry
static const int FOOTER_H     = 20;
static const int LIST_BOT     = H - MARGIN - FOOTER_H;
static const int VISIBLE      = (LIST_BOT - LIST_TOP) / ITEM_H;
static const int LIST_X       = MARGIN + 6;

// ── main ────────────────────────────────────────────────────────────────────
int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* win = SDL_CreateWindow("DOS Games",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        W, H, SDL_WINDOW_FULLSCREEN);
    if (!win) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* r = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!r) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }

    auto games = scan_games();
    int sel = 0;
    int scroll = 0;
    uint32_t ticks = 0;

    bool run = true;
    while (run) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) run = false;

            if (e.type == SDL_KEYDOWN) {
                auto k = e.key.keysym.sym;

                if (!games.empty()) {
                    if (k == SDLK_DOWN || k == SDLK_j) {
                        sel = (sel + 1) % (int)games.size();
                    } else if (k == SDLK_UP || k == SDLK_k) {
                        sel = (sel - 1 + (int)games.size()) % (int)games.size();
                    } else if (k == SDLK_PAGEDOWN) {
                        sel = std::min(sel + VISIBLE, (int)games.size() - 1);
                    } else if (k == SDLK_PAGEUP) {
                        sel = std::max(sel - VISIBLE, 0);
                    } else if (k == SDLK_HOME) {
                        sel = 0;
                    } else if (k == SDLK_END) {
                        sel = (int)games.size() - 1;
                    } else if (k == SDLK_RETURN) {
                        launch_game(games[sel]);
                        games = scan_games();
                        if (sel >= (int)games.size())
                            sel = games.empty() ? 0 : (int)games.size() - 1;
                    }

                    // keep selection visible
                    if (sel < scroll) scroll = sel;
                    if (sel >= scroll + VISIBLE) scroll = sel - VISIBLE + 1;
                }

                if (k == SDLK_ESCAPE || k == SDLK_q)
                    run = false;
            }
        }

        ticks = SDL_GetTicks();

        // ── background ──
        set_color(r, COL_BG);
        SDL_RenderClear(r);

        // ── outer border (double line) ──
        set_color(r, COL_BORDER);
        draw_box(r, 2, 2, W - 4, H - 4, 1);
        draw_box(r, 4, 4, W - 8, H - 8, 1);

        // ── header background stripe ──
        set_color(r, COL_HEADER_BG);
        SDL_Rect hdr = {5, 5, W - 10, HEADER_H - 2};
        SDL_RenderFillRect(r, &hdr);

        // ── title ──
        set_color(r, COL_TITLE);
        draw_text_centered(r, W / 2, TITLE_Y, "DOS GAMES", TITLE_SCALE);

        // ── header separator ──
        set_color(r, COL_BORDER);
        draw_hline(r, 4, W - 4, HEADER_H, 1);
        draw_hline(r, 4, W - 4, HEADER_H + 2, 1);

        // ── game list ──
        if (games.empty()) {
            set_color(r, COL_EMPTY);
            draw_text_centered(r, W / 2, H / 2 - 16, "No games found", 1);
            set_color(r, COL_FOOTER);
            draw_text_centered(r, W / 2, H / 2 + 2,
                               "Put games in /data/roms/dos/", 1);
        } else {
            int count = (int)games.size();
            int visible = std::min(VISIBLE, count);

            for (int i = 0; i < visible; i++) {
                int idx = scroll + i;
                if (idx >= count) break;

                int y = LIST_TOP + i * ITEM_H;

                if (idx == sel) {
                    // selection highlight bar
                    set_color(r, COL_SEL_BG);
                    SDL_Rect bar = {MARGIN + 2, y - 1, W - MARGIN * 2 - 4, ITEM_H};
                    SDL_RenderFillRect(r, &bar);

                    // blinking arrow
                    if ((ticks / 400) % 2 == 0) {
                        set_color(r, COL_ARROW);
                        draw_text(r, LIST_X, y + 2, ">", 1);
                    }

                    // selected text in white
                    set_color(r, COL_TEXT_SEL);
                } else {
                    set_color(r, COL_TEXT);
                }

                // truncate name to fit
                std::string name = games[idx];
                int max_chars = (W - LIST_X - MARGIN - 30) / 8;
                if ((int)name.size() > max_chars)
                    name = name.substr(0, max_chars - 2) + "..";

                draw_text(r, LIST_X + 14, y + 2, name.c_str(), 1);
            }

            // ── scroll indicators ──
            if (scroll > 0) {
                set_color(r, COL_ARROW);
                draw_text_centered(r, W / 2, LIST_TOP - 10, "---", 1);
            }
            if (scroll + VISIBLE < count) {
                set_color(r, COL_ARROW);
                draw_text_centered(r, W / 2, LIST_BOT + 1, "---", 1);
            }

            // ── item counter ──
            char counter[32];
            snprintf(counter, sizeof(counter), "%d/%d", sel + 1, count);
            set_color(r, COL_FOOTER);
            draw_text(r, W - MARGIN - text_width(counter) - 6,
                      H - FOOTER_H + 4, counter, 1);
        }

        // ── footer separator ──
        set_color(r, COL_BORDER);
        draw_hline(r, 4, W - 4, H - MARGIN - FOOTER_H - 2, 1);

        // ── footer key hints ──
        set_color(r, COL_FOOTER);
        draw_text(r, MARGIN + 6, H - FOOTER_H + 4,
                  "Up/Dn:Move  Enter:Play  Esc:Quit", 1);

        SDL_RenderPresent(r);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
