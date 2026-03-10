#include <SDL2/SDL.h>
#include <dirent.h>
#include <vector>
#include <string>
#include <algorithm>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
#include <cstring>
#include <cctype>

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

static const Color COL_BG        = {  0,   0, 100};
static const Color COL_BORDER    = {  0, 170, 170};
static const Color COL_TITLE     = {255, 255,  85};
static const Color COL_TEXT      = {170, 170, 170};
static const Color COL_TEXT_SEL  = {255, 255, 255};
static const Color COL_SEL_BG    = {  0,  80, 120};
static const Color COL_ARROW     = { 85, 255,  85};
static const Color COL_FOOTER    = {100, 100, 130};
static const Color COL_EMPTY     = {120, 120, 140};
static const Color COL_HEADER_BG = {  0,  50,  80};
static const Color COL_OVERLAY   = {  0,   0,  30};

// ── drawing helpers ──────────────────────────────────────────────────────────
static Uint32 map_color(SDL_Surface* s, Color c)
{
    return SDL_MapRGB(s->format, c.r, c.g, c.b);
}

static void fill_rect(SDL_Surface* s, int x, int y, int w, int h, Color c)
{
    SDL_Rect rc = {x, y, w, h};
    SDL_FillRect(s, &rc, map_color(s, c));
}

static void draw_char(SDL_Surface* s, int x, int y, char ch, int scale, Color c)
{
    int idx = ch - 32;
    if (idx < 0 || idx >= 95) idx = '?' - 32;
    const uint8_t* glyph = font8x8[idx];
    Uint32 col = map_color(s, c);
    for (int row = 0; row < 8; row++) {
        uint8_t bits = glyph[row];
        for (int bit = 0; bit < 8; bit++) {
            if (bits & (1 << bit)) {
                SDL_Rect px = {x + bit * scale, y + row * scale, scale, scale};
                SDL_FillRect(s, &px, col);
            }
        }
    }
}

static void draw_text(SDL_Surface* s, int x, int y, const char* text,
                      Color c, int scale = 1)
{
    for (const char* p = text; *p; p++) {
        draw_char(s, x, y, *p, scale, c);
        x += 8 * scale;
    }
}

static int text_width(const char* text, int scale = 1)
{
    return (int)strlen(text) * 8 * scale;
}

static void draw_text_centered(SDL_Surface* s, int cx, int y,
                                const char* text, Color c, int scale = 1)
{
    draw_text(s, cx - text_width(text, scale) / 2, y, text, c, scale);
}

static void draw_hline(SDL_Surface* s, int x1, int x2, int y,
                       Color c, int thick = 1)
{
    SDL_Rect rc = {x1, y, x2 - x1, thick};
    SDL_FillRect(s, &rc, map_color(s, c));
}

static void draw_box(SDL_Surface* s, int x, int y, int w, int h,
                     Color c, int thick = 1)
{
    Uint32 col = map_color(s, c);
    SDL_Rect top = {x, y, w, thick};              SDL_FillRect(s, &top, col);
    SDL_Rect bot = {x, y + h - thick, w, thick};  SDL_FillRect(s, &bot, col);
    SDL_Rect lft = {x, y, thick, h};              SDL_FillRect(s, &lft, col);
    SDL_Rect rgt = {x + w - thick, y, thick, h};  SDL_FillRect(s, &rgt, col);
}

// ── game directory utilities ─────────────────────────────────────────────────
static std::string to_upper(const std::string& s)
{
    std::string r = s;
    for (char& c : r) c = (char)toupper((unsigned char)c);
    return r;
}

// Returns the exe/bat from launch.txt if present, otherwise "".
static std::string find_launch_txt(const std::string& dir)
{
    const char* names[] = {"launch.txt", "LAUNCH.TXT", nullptr};
    for (int i = 0; names[i]; ++i) {
        FILE* f = fopen((dir + "/" + names[i]).c_str(), "r");
        if (!f) continue;
        char buf[256] = {};
        bool ok = (fgets(buf, sizeof(buf), f) != nullptr);
        fclose(f);
        if (ok) {
            std::string cmd = buf;
            while (!cmd.empty() &&
                   (cmd.back() == '\n' || cmd.back() == '\r' || cmd.back() == ' '))
                cmd.pop_back();
            if (!cmd.empty()) return cmd;
        }
    }
    return "";
}

// Returns all .EXE and .BAT files in the directory, sorted alphabetically.
static std::vector<std::string> find_all_executables(const std::string& dir)
{
    std::vector<std::string> result;
    DIR* d = opendir(dir.c_str());
    if (!d) return result;
    struct dirent* ent;
    while ((ent = readdir(d))) {
        std::string name = ent->d_name;
        if (name.size() > 4) {
            std::string ext = to_upper(name.substr(name.size() - 4));
            if (ext == ".EXE" || ext == ".BAT") result.push_back(name);
        }
    }
    closedir(d);
    std::sort(result.begin(), result.end());
    return result;
}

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

// ── layout constants ─────────────────────────────────────────────────────────
static const int W           = 400;
static const int H           = 240;
static const int MARGIN      = 6;
static const int TITLE_Y     = 6;
static const int TITLE_SCALE = 2;
static const int TEXT_SCALE  = 2;   // 16 px tall list text
static const int HEADER_H    = TITLE_Y + 8 * TITLE_SCALE + 8;   // = 30
static const int LIST_TOP    = HEADER_H + 4;                     // = 34
static const int ITEM_H      = 8 * TEXT_SCALE + 4;              // = 20
static const int FOOTER_H    = 18;
static const int LIST_BOT    = H - MARGIN - FOOTER_H;            // = 216
static const int VISIBLE     = (LIST_BOT - LIST_TOP) / ITEM_H;  // = 9
static const int LIST_X      = MARGIN + 4;
static const int MAX_CHARS   = (W - LIST_X - MARGIN - 8 * TEXT_SCALE * 2 - 4)
                               / (8 * TEXT_SCALE);

// Dosbox config – world-readable location on the data partition
static const char* DOSBOX_CONF = "/data/config/dosbox-staging.conf";

// ── launcher ─────────────────────────────────────────────────────────────────
// Hides dosmenu, runs dosbox, then shows dosmenu again.
// Hiding the window lets Sway give proper focus to the dosbox window.
static void do_launch(SDL_Window* win, SDL_Surface*& screen,
                      const std::string& dir, const std::string& exe)
{
    std::string mount_cmd = "mount c " + dir;

    SDL_HideWindow(win);

    pid_t p = fork();
    if (p == 0) {
        if (exe.empty()) {
            execlp("dosbox", "dosbox",
                   "-conf", DOSBOX_CONF,
                   "-c", mount_cmd.c_str(),
                   "-c", "c:",
                   nullptr);
        } else {
            execlp("dosbox", "dosbox",
                   "-conf", DOSBOX_CONF,
                   "-c", mount_cmd.c_str(),
                   "-c", "c:",
                   "-c", exe.c_str(),
                   nullptr);
        }
        _exit(1);
    }
    waitpid(p, nullptr, 0);

    SDL_ShowWindow(win);
    SDL_FlushEvents(SDL_FIRSTEVENT, SDL_LASTEVENT);  // discard stale events
    screen = SDL_GetWindowSurface(win);
}

// ── exe picker popup ──────────────────────────────────────────────────────────
// Shows a modal popup when a game directory has multiple executables.
// Returns the chosen filename, or "" if the user cancelled.
// The special value "[DOS Prompt]" means: just mount C:, no exe.
static std::string pick_exe(SDL_Window* win, SDL_Surface*& screen,
                             const std::string& game,
                             const std::vector<std::string>& exes)
{
    // First entry is always the DOS prompt option
    std::vector<std::string> entries = {"[DOS Prompt]"};
    entries.insert(entries.end(), exes.begin(), exes.end());

    // Popup geometry
    const int PW   = 300;
    const int PH   = 190;
    const int PX   = (W - PW) / 2;   // = 50
    const int PY   = (H - PH) / 2;   // = 25
    // Header: game name at PY+8 (scale 1), separator at PY+22/24
    const int PSEP = PY + 22;
    const int PTOP = PSEP + 6;       // list starts here
    const int PBOT = PY + PH - 20;  // list ends here (room for footer)
    const int PVIS = (PBOT - PTOP) / ITEM_H;  // visible items
    // Max chars for an exe name inside the popup
    const int PMAXC = (PW - 12 - 8 * TEXT_SCALE - 4 - 14) / (8 * TEXT_SCALE);

    int sel = 0, scroll = 0;

    while (true) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) return "";

            if (e.type == SDL_KEYDOWN) {
                auto k = e.key.keysym.sym;
                if (k == SDLK_ESCAPE) return "";
                if (k == SDLK_DOWN || k == SDLK_j)
                    sel = std::min(sel + 1, (int)entries.size() - 1);
                if (k == SDLK_UP || k == SDLK_k)
                    sel = std::max(sel - 1, 0);
                if (k == SDLK_RETURN) return entries[sel];
                if (sel < scroll) scroll = sel;
                if (sel >= scroll + PVIS) scroll = sel - PVIS + 1;
            }

            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                int mx = e.button.x, my = e.button.y;
                // Click outside popup = cancel
                if (mx < PX || mx >= PX + PW || my < PY || my >= PY + PH)
                    return "";
                if (my >= PTOP && my < PBOT) {
                    int clicked = scroll + (my - PTOP) / ITEM_H;
                    if (clicked >= 0 && clicked < (int)entries.size()) {
                        if (clicked == sel) return entries[sel];
                        sel = clicked;
                        if (sel < scroll) scroll = sel;
                        if (sel >= scroll + PVIS) scroll = sel - PVIS + 1;
                    }
                }
            }

            if (e.type == SDL_MOUSEWHEEL) {
                if (e.wheel.y < 0) sel = std::min(sel + 1, (int)entries.size() - 1);
                else if (e.wheel.y > 0) sel = std::max(sel - 1, 0);
                if (sel < scroll) scroll = sel;
                if (sel >= scroll + PVIS) scroll = sel - PVIS + 1;
            }
        }

        uint32_t ticks = SDL_GetTicks();

        // Dark overlay
        SDL_FillRect(screen, NULL, map_color(screen, COL_OVERLAY));

        // Popup shadow
        fill_rect(screen, PX + 4, PY + 4, PW, PH, {0, 0, 20});

        // Popup background + border
        fill_rect(screen, PX, PY, PW, PH, COL_BG);
        fill_rect(screen, PX + 2, PY + 2, PW - 4, 18, COL_HEADER_BG);
        draw_box(screen, PX, PY, PW, PH, COL_BORDER, 2);

        // Game name in header
        std::string gname = game;
        if ((int)gname.size() > (PW - 16) / 8)
            gname = gname.substr(0, (PW - 16) / 8 - 2) + "..";
        draw_text_centered(screen, PX + PW / 2, PY + 7, gname.c_str(), COL_TITLE, 1);

        // Separator
        draw_hline(screen, PX + 2, PX + PW - 2, PSEP,     COL_BORDER, 1);
        draw_hline(screen, PX + 2, PX + PW - 2, PSEP + 2, COL_BORDER, 1);

        // Entry list
        int vis = std::min(PVIS, (int)entries.size());
        for (int i = 0; i < vis; i++) {
            int idx = scroll + i;
            if (idx >= (int)entries.size()) break;
            int y = PTOP + i * ITEM_H;

            std::string name = entries[idx];
            if ((int)name.size() > PMAXC) name = name.substr(0, PMAXC - 2) + "..";

            Color tc = (idx == 0) ? COL_FOOTER : COL_TEXT; // [DOS Prompt] dimmed

            if (idx == sel) {
                fill_rect(screen, PX + 2, y - 1, PW - 4, ITEM_H, COL_SEL_BG);
                if ((ticks / 400) % 2 == 0)
                    draw_text(screen, PX + 6, y + 2, ">", COL_ARROW, TEXT_SCALE);
                draw_text(screen, PX + 6 + 8 * TEXT_SCALE + 4, y + 2,
                          name.c_str(), COL_TEXT_SEL, TEXT_SCALE);
            } else {
                draw_text(screen, PX + 6 + 8 * TEXT_SCALE + 4, y + 2,
                          name.c_str(), tc, TEXT_SCALE);
            }
        }

        // Scroll indicators
        if (scroll > 0)
            draw_text(screen, PX + PW - 14, PTOP + 2, "^", COL_ARROW, 1);
        if (scroll + PVIS < (int)entries.size())
            draw_text(screen, PX + PW - 14, PBOT - 10, "v", COL_ARROW, 1);

        // Footer hint
        draw_text_centered(screen, PX + PW / 2, PY + PH - 14,
                           "Enter:Run  Esc:Cancel", COL_FOOTER, 1);

        SDL_UpdateWindowSurface(win);
        SDL_Delay(16);
    }
}

// ── launch orchestrator ───────────────────────────────────────────────────────
static void handle_launch(SDL_Window* win, SDL_Surface*& screen,
                          const std::string& game)
{
    std::string dir = "/data/roms/dos/" + game;

    // 1. Explicit launch command in launch.txt?
    std::string exe = find_launch_txt(dir);
    if (!exe.empty()) {
        do_launch(win, screen, dir, exe);
        return;
    }

    // 2. Scan for executables
    auto all = find_all_executables(dir);
    if (all.empty()) {
        // No executables found – just open DOS prompt
        do_launch(win, screen, dir, "");
    } else if (all.size() == 1) {
        // Only one choice – launch it directly
        do_launch(win, screen, dir, all[0]);
    } else {
        // Multiple executables – let the user pick
        std::string picked = pick_exe(win, screen, game, all);
        if (picked.empty()) return;  // cancelled
        do_launch(win, screen, dir, (picked == "[DOS Prompt]") ? "" : picked);
    }
}

// ── main ─────────────────────────────────────────────────────────────────────
int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* win = SDL_CreateWindow("DOS Games",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        W, H, SDL_WINDOW_FULLSCREEN_DESKTOP);
    if (!win) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_ShowCursor(SDL_ENABLE);

    SDL_Surface* screen = SDL_GetWindowSurface(win);
    if (!screen) {
        fprintf(stderr, "SDL_GetWindowSurface failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }

    auto games = scan_games();
    int sel    = 0;
    int scroll = 0;
    uint32_t ticks = 0;

    bool run = true;
    while (run) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) run = false;

            // ── keyboard ──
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
                        handle_launch(win, screen, games[sel]);
                        games = scan_games();
                        if (sel >= (int)games.size())
                            sel = games.empty() ? 0 : (int)games.size() - 1;
                    }

                    if (sel < scroll) scroll = sel;
                    if (sel >= scroll + VISIBLE) scroll = sel - VISIBLE + 1;
                }

                if (k == SDLK_ESCAPE || k == SDLK_q)
                    run = false;
            }

            // ── mouse click ──
            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                int my = e.button.y;
                if (!games.empty() && my >= LIST_TOP && my < LIST_BOT) {
                    int clicked = scroll + (my - LIST_TOP) / ITEM_H;
                    if (clicked >= 0 && clicked < (int)games.size()) {
                        if (clicked == sel) {
                            handle_launch(win, screen, games[sel]);
                            games = scan_games();
                            if (sel >= (int)games.size())
                                sel = games.empty() ? 0 : (int)games.size() - 1;
                        } else {
                            sel = clicked;
                            if (sel < scroll) scroll = sel;
                            if (sel >= scroll + VISIBLE) scroll = sel - VISIBLE + 1;
                        }
                    }
                }
            }

            // ── mouse wheel ──
            if (e.type == SDL_MOUSEWHEEL && !games.empty()) {
                if (e.wheel.y < 0)
                    sel = std::min(sel + 1, (int)games.size() - 1);
                else if (e.wheel.y > 0)
                    sel = std::max(sel - 1, 0);
                if (sel < scroll) scroll = sel;
                if (sel >= scroll + VISIBLE) scroll = sel - VISIBLE + 1;
            }
        }

        ticks = SDL_GetTicks();

        // ── background ──
        SDL_FillRect(screen, NULL, map_color(screen, COL_BG));

        // ── outer border (double line) ──
        draw_box(screen, 2, 2, W - 4, H - 4, COL_BORDER, 1);
        draw_box(screen, 4, 4, W - 8, H - 8, COL_BORDER, 1);

        // ── header stripe ──
        fill_rect(screen, 5, 5, W - 10, HEADER_H - 2, COL_HEADER_BG);

        // ── title ──
        draw_text_centered(screen, W / 2, TITLE_Y, "DOS GAMES",
                           COL_TITLE, TITLE_SCALE);

        // ── header separator ──
        draw_hline(screen, 4, W - 4, HEADER_H,     COL_BORDER, 1);
        draw_hline(screen, 4, W - 4, HEADER_H + 2, COL_BORDER, 1);

        // ── game list ──
        if (games.empty()) {
            draw_text_centered(screen, W / 2, H / 2 - 16,
                               "No games found", COL_EMPTY, TEXT_SCALE);
            draw_text_centered(screen, W / 2, H / 2 + 8,
                               "/data/roms/dos/", COL_FOOTER, 1);
        } else {
            int count   = (int)games.size();
            int visible = std::min(VISIBLE, count);

            for (int i = 0; i < visible; i++) {
                int idx = scroll + i;
                if (idx >= count) break;
                int y = LIST_TOP + i * ITEM_H;

                std::string name = games[idx];
                if ((int)name.size() > MAX_CHARS)
                    name = name.substr(0, MAX_CHARS - 2) + "..";

                if (idx == sel) {
                    fill_rect(screen, MARGIN + 2, y - 1,
                              W - MARGIN * 2 - 4, ITEM_H, COL_SEL_BG);
                    if ((ticks / 400) % 2 == 0)
                        draw_text(screen, LIST_X, y + 2, ">",
                                  COL_ARROW, TEXT_SCALE);
                    draw_text(screen, LIST_X + 8 * TEXT_SCALE + 4, y + 2,
                              name.c_str(), COL_TEXT_SEL, TEXT_SCALE);
                } else {
                    draw_text(screen, LIST_X + 8 * TEXT_SCALE + 4, y + 2,
                              name.c_str(), COL_TEXT, TEXT_SCALE);
                }
            }

            // Scroll indicators (small, right edge)
            if (scroll > 0)
                draw_text(screen, W - MARGIN - 10, LIST_TOP + 2,
                          "^", COL_ARROW, 1);
            if (scroll + VISIBLE < count)
                draw_text(screen, W - MARGIN - 10, LIST_BOT - 10,
                          "v", COL_ARROW, 1);

            // Item counter
            char counter[32];
            snprintf(counter, sizeof(counter), "%d/%d", sel + 1, count);
            draw_text(screen,
                      W - MARGIN - text_width(counter) - 6,
                      H - FOOTER_H + 4,
                      counter, COL_FOOTER, 1);
        }

        // ── footer separator ──
        draw_hline(screen, 4, W - 4, H - MARGIN - FOOTER_H - 2,
                   COL_BORDER, 1);

        // ── footer hints ──
        draw_text(screen, MARGIN + 6, H - FOOTER_H + 4,
                  "Arrows:Move  Enter/Click:Play  Esc:Quit", COL_FOOTER, 1);

        SDL_UpdateWindowSurface(win);
        SDL_Delay(16);
    }

    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
