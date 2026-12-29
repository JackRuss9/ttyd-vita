/* The menus, as in the other ports: settings (D-pad right + Square) and cheats (D-pad left + Circle).
 * settings.txt and cheats.txt in ux0:data/ttyd are made with the defaults at the first start and written when a
 * menu closes. Settings under Paper Cut's own names (its docs) are Paper Cut's: it reads the same settings.txt, and a
 * line added there by hand is kept.
 * The menu takes the pad while it is open; it is drawn by the display's thread into the finished picture. */
#include <psp2/ctrl.h>
#include <psp2/io/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/seqdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "port/settings.h"
#include "port/toggles.h"

#define DATA "ux0:data/ttyd"
extern volatile int aurora_vita_show_fps;
extern void (*volatile aurora_vita_overlay_hook)(void* address, unsigned stride, unsigned width, unsigned height);
extern float gPortRunSpeed;
extern int gPortTextSpeed;
int portFoeHpTest(int hp);

int gVitaTrim = 1;      /* gx_aurora.cpp */
int gVitaFrameSkip = 0; /* undrawn_pc.c */
int gVitaAutoAttack, gVitaAutoGuard, gVitaAutoSuperguard; /* gameplus_pc.c, battle_ac.c */
int gVitaAutoStylish;   /* battle_acrobat.c */
int gVitaAlwaysEscape, gVitaNoEnemyEscape; /* battle_event_default.c */
int gVitaBingo;         /* battle_break_slot.c */
int gVitaExp100;        /* gameplus2_pc.c */
int gVitaExpTimes = 1;  /* gameplus2_pc.c */
int aurora_vita_shaders_waiting(void);

typedef struct {
    const char *key, *label;
    const int* values;
    const char* const* names; /* NULL: the number (values NULL too: 0 to 100 %) */
    int count, def;
    int value;
} Item;

static const int kOff[] = {0, 1};
static const char* const kOffNames[] = {"OFF", "ON"};
static const int kSteps[] = {0, 1, 2, 3, 4};
static const char* const kScreen[] = {"4:3", "16:9"};
static const char* const kText[] = {"NORMAL", "X2", "X4", "INSTANT"};
static const char* const kSave[] = {"OFF", "EVERY ROOM", "2 MINUTES", "5 MINUTES", "10 MINUTES"};
static const char* const kSkip[] = {"OFF", "UP TO 1", "UP TO 2"};
static const int kTimes[] = {1, 2, 4, 8, 16};
static const char* const kTimesNames[] = {"X1", "X2", "X4", "X8", "X16"};
static const int kPercent[] = {0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
static const int kRun[] = {100, 125, 150};
#define ONOFF kOff, kOffNames, 2
#define NUM(a) (int)(sizeof(a) / sizeof((a)[0]))

enum { S_AUTOSAVE, S_FRAMESKIP, S_MUSIC, S_SCREEN, S_FPS, S_NOTICE, S_SKIP, S_SOUNDS, S_TEXT, S_BASIC,
       A_COPIES = S_BASIC, A_CROWD, A_CHARS, A_HITS, A_TEXTURES, A_KEPT, A_BATCHES, A_MESHES, A_MATERIALS, A_NATIVE, A_PARALLEL, A_REMEMBER, A_SHADOWS, A_EXTRAS, A_SOLID, A_SOUND, A_TRIM, A_THREADS, S_COUNT };
static Item sSettings[S_COUNT] = {
    {"autosave", "AUTOSAVE", kSteps, kSave, 5, 0},
    {"frame_skip", "FRAME SKIP (GAME SPEED)", kSteps, kSkip, 3, 0},
    {"music_volume", "MUSIC VOLUME", kPercent, NULL, 11, 100},
    {"widescreen", "SCREEN (NEXT START)", kOff, kScreen, 2, 1},
    {"show_fps", "SHOW FPS", ONOFF, 0},
    {"shader_notice", "SHOW SHADERS BEING COMPILED", ONOFF, 1},
    {"skip_intro", "SKIP INTRO (NEXT START)", ONOFF, 0},
    {"sfx_volume", "SOUND VOLUME", kPercent, NULL, 11, 100},
    {"text_speed", "TEXT SPEED", kSteps, kText, 4, 0},
    /* advanced */
    {"copy_overlap", "COPIES WITHOUT WAITING (NEXT START)", ONOFF, 1},
    {"crowd_batches", "CROWDS TOGETHER (NEXT START)", ONOFF, 1},
    {"fast_characters", "FAST CHARACTERS (NEXT START)", ONOFF, 1},
    {"fast_collisions", "FAST COLLISIONS (NEXT START)", ONOFF, 1},
    {"fast_textures", "FAST TEXTURES (NEXT START)", ONOFF, 1},
    {"kept_parts", "KEPT CHARACTER PARTS (NEXT START)", ONOFF, 1},
    {"map_batches", "MAP PARTS TOGETHER (NEXT START)", ONOFF, 1},
    {"map_meshes", "MAP MESHES IN GPU MEMORY (NEXT START)", ONOFF, 1},
    {"material_reuse", "MATERIAL REUSE (NEXT START)", ONOFF, 1},
    {"native_draws", "NATIVE DRAWS (NEXT START)", ONOFF, 1},
    {"parallel_drawing", "PARALLEL DRAWING (NEXT START)", ONOFF, 1},
    {"remember_map", "REMEMBERED MAP DRAWS (NEXT START)", ONOFF, 1},
    {"shadow_batches", "SHADOWS TOGETHER (NEXT START)", ONOFF, 1},
    {"skip_extras", "SKIP UNUSED PC EXTRAS (NEXT START)", ONOFF, 1},
    {"solid_draws", "SOLID DRAWS (NEXT START)", ONOFF, 1},
    {"sound", "SOUND (NEXT START)", ONOFF, 1},
    {"texture_cleaning", "TEXTURE CLEANING", ONOFF, 1},
    {"threads", "THREE CORES (NEXT START)", ONOFF, 1},
};
enum { C_EXP100, C_COINS, C_PIECES, C_AUTO_ATTACK, C_AUTO_GUARD, C_AUTO_STYLISH, C_AUTO_SUPER, C_BINGO, C_NO_ESCAPE, C_FOES, C_EXP, C_FP, C_HP, C_RUN, C_ESCAPE, C_STAR, C_COUNT };
static Item sCheats[C_COUNT] = {
    {"exp_100", "100 STAR POINTS EACH BATTLE", ONOFF, 0},
    {"coins", "999 COINS", ONOFF, 0},
    {"star_pieces", "999 STAR PIECES", ONOFF, 0},
    {"auto_attack", "AUTO ATTACK (ACTION COMMANDS)", ONOFF, 0},
    {"auto_guard", "AUTO GUARD", ONOFF, 0},
    {"auto_stylish", "AUTO STYLISH", ONOFF, 0},
    {"auto_superguard", "AUTO SUPERGUARD", ONOFF, 0},
    {"always_bingo", "BINGO ALWAYS WINS (NO POISON)", ONOFF, 0},
    {"no_enemy_escape", "ENEMIES CANNOT RUN AWAY", ONOFF, 0},
    {"weak_enemies", "ENEMIES WITH 1 HP", ONOFF, 0},
    {"exp_times", "EXPERIENCE (STAR POINTS)", kTimes, kTimesNames, 5, 1},
    {"full_fp", "FP ALWAYS FULL", ONOFF, 0},
    {"full_hp", "HP ALWAYS FULL (AND PARTNERS)", ONOFF, 0},
    {"run_speed_cheat", "RUN SPEED", kRun, NULL, 3, 100},
    {"always_escape", "RUNNING AWAY ALWAYS WORKS", ONOFF, 0},
    {"full_star_power", "STAR POWER ALWAYS FULL", ONOFF, 0},
};

typedef struct { const char *title, *help; Item* items; int count, submenu; } Menu;
static const Menu kSettings = {"SETTINGS", "GREEN: CHANGED FROM THE DEFAULT", sSettings, S_BASIC, 1};
static const Menu kAdvanced = {"ADVANCED SETTINGS", "LEAVE THESE ALONE TO PLAY. GREEN: CHANGED", sSettings + S_BASIC, S_COUNT - S_BASIC, 0};
static const Menu kCheats = {"CHEATS", "ALL OFF: THE ORIGINAL GAME", sCheats, C_COUNT, 0};
static const Menu* volatile sMenu; /* NULL: closed */
static volatile int sSelected;
static int sChanged;

/* ------------------------------------------------------------- the files */
static char sOther[4096]; /* settings.txt's lines that are not this menu's: kept */

static void save(const char* path, const char* title, const Item* items, int n, const char* other) {
    FILE* f = fopen(path, "w");
    int i, k;
    if (f == NULL) {
        printf("[menu] %s could not be written\n", path);
        return;
    }
    fprintf(f, "# %s\n", title);
    for (i = 0; i < n; i++) {
        const Item* it = &items[i];
        if (items == sSettings && i == S_BASIC) {
            fprintf(f, "# Advanced\n");
        }
        fprintf(f, "# %s:", it->label);
        for (k = 0; k < it->count; k++) {
            if (it->names != NULL) {
                fprintf(f, " %d %s%s", it->values[k], it->names[k], k + 1 < it->count ? "," : "");
            } else {
                fprintf(f, " %d%s", it->values[k], k + 1 < it->count ? "," : "");
            }
        }
        fprintf(f, " (default %d)\n%s=%d\n", it->def, it->key, it->value);
    }
    if (other != NULL && other[0] != '\0') {
        fprintf(f, "# Added by hand (Paper Cut's own names)\n%s", other);
    }
    fclose(f);
}

static void load(const char* path, Item* items, int n, char* other, size_t size) {
    char text[256];
    FILE* f = fopen(path, "r");
    int i, k;
    for (i = 0; i < n; i++) {
        items[i].value = items[i].def;
    }
    if (f == NULL) {
        return;
    }
    while (fgets(text, sizeof text, f) != NULL) {
        char* eq = strchr(text, '=');
        text[strcspn(text, "\r\n")] = '\0';
        if (text[0] == '#' || eq == NULL) {
            continue;
        }
        for (i = 0; i < n; i++) {
            const size_t len = strlen(items[i].key);
            if (strncmp(text, items[i].key, len) == 0 && text[len] == '=') {
                break;
            }
        }
        if (i == n) {
            if (other != NULL && strlen(other) + strlen(text) + 2 < size && strcmp(text, "ambience_volume") != 0) {
                strcat(strcat(other, text), "\n");
            }
            continue;
        }
        for (k = 0; k < items[i].count; k++) {
            if (items[i].values[k] == atoi(eq + 1)) {
                items[i].value = items[i].values[k];
            }
        }
    }
    fclose(f);
}

static void saveAll(void) {
    save(DATA "/settings.txt", "Paper Mario TTYD for the PS Vita: settings (D-pad right + Square in the game)", sSettings, S_COUNT, sOther);
    save(DATA "/cheats.txt", "Paper Mario TTYD for the PS Vita: cheats (D-pad left + Circle in the game)", sCheats, C_COUNT, NULL);
}

/* ------------------------------------------------------------- what they do */
static void setPaperCut(const char* key, int value) {
    int* p = portSettingsFind(key);
    if (p != NULL) {
        *p = value;
    }
}

static void apply(void) {
    static const int speeds[] = {100, 200, 400, 10000};
    aurora_vita_show_fps = sSettings[S_FPS].value;
    gVitaTrim = sSettings[A_TRIM].value;
    gVitaFrameSkip = sSettings[S_FRAMESKIP].value;
    gVitaExpTimes = sCheats[C_EXP].value;
    gVitaExp100 = sCheats[C_EXP100].value;
    gVitaAutoAttack = sCheats[C_AUTO_ATTACK].value;
    gVitaAutoGuard = sCheats[C_AUTO_GUARD].value;
    gVitaAutoSuperguard = sCheats[C_AUTO_SUPER].value;
    gVitaAutoStylish = sCheats[C_AUTO_STYLISH].value;
    gVitaBingo = sCheats[C_BINGO].value;
    gVitaAlwaysEscape = sCheats[C_ESCAPE].value;
    gVitaNoEnemyEscape = sCheats[C_NO_ESCAPE].value;
    setPaperCut("autosave", sSettings[S_AUTOSAVE].value);
    setPaperCut("music_volume", sSettings[S_MUSIC].value);
    setPaperCut("sfx_volume", sSettings[S_SOUNDS].value);
    setPaperCut("ambience_volume", sSettings[S_SOUNDS].value);
    gPortTextSpeed = speeds[sSettings[S_TEXT].value];
    gPortRunSpeed = sCheats[C_RUN].value / 100.0f;
}

static void fill(BattleUnit* u, int hp, int fp) {
    if (u != NULL) {
        if (hp && u->currentHp > 0) {
            u->currentHp = u->maxHp;
        }
        if (fp) {
            u->currentFp = u->maxFp;
        }
    }
}

static void cheats(void) {
    PouchData* p;
    const int seq = seqGetSeq(), hp = sCheats[C_HP].value, fp = sCheats[C_FP].value;
    int i;
    if ((seq != SEQ_GAME && seq != SEQ_BATTLE) || gp == NULL || (p = pouchGetPtr()) == NULL || p->maximumHP <= 0) {
        return;
    }
    if (sCheats[C_COINS].value) {
        p->coins = 999;
    }
    if (sCheats[C_PIECES].value) {
        p->starPieceCount = 999;
    }
    if (hp && p->currentHP > 0) {
        p->currentHP = p->maximumHP;
        for (i = 1; i < 8; i++) {
            if (p->partyData[i].flags & POUCH_PARTY_FLAG_JOINED) {
                p->partyData[i].currentHP = p->partyData[i].maximumHP;
            }
        }
    }
    if (fp) {
        p->currentFP = p->maximumFP;
    }
    if (sCheats[C_STAR].value) {
        p->currentSP = p->maximumSP;
    }
    if (gp->inBattle && _battleWorkPointer != NULL) {
        if (hp || fp) {
            BattleUnit* mario = BattleGetMarioPtr(_battleWorkPointer);
            fill(mario, hp, fp);
            fill(BattleGetPartyPtr(_battleWorkPointer), hp, 0);
        }
        if (sCheats[C_FOES].value) {
            for (i = 0; i < BATTLE_UNIT_MAX; i++) {
                BattleUnit* u = BattleGetUnitPtr(_battleWorkPointer, i);
                if (u != NULL && u->alliance == 1 && u->currentHp > 1) {
                    u->currentHp = 1;
                }
            }
        }
    }
}

/* ------------------------------------------------------------- the picture (the display's thread) */
typedef struct { char c; unsigned char rows[7]; } Glyph;
static const Glyph kFont[] = {
    {' ', {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}, {'(', {0x02, 0x04, 0x08, 0x08, 0x08, 0x04, 0x02}},
    {')', {0x08, 0x04, 0x02, 0x02, 0x02, 0x04, 0x08}}, {'%', {0x19, 0x19, 0x02, 0x04, 0x08, 0x13, 0x13}},
    {'+', {0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00}}, {'-', {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00}},
    {'.', {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C}}, {'/', {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10}},
    {':', {0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00}}, {'0', {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}},
    {'1', {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}}, {'2', {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F}},
    {'3', {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E}}, {'4', {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}},
    {'5', {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E}}, {'6', {0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E}},
    {'7', {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08}}, {'8', {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}},
    {'9', {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C}}, {'A', {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'B', {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}}, {'C', {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}},
    {'D', {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E}}, {'E', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}},
    {'F', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10}}, {'G', {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F}},
    {'H', {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}}, {'I', {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}},
    {'J', {0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C}}, {'K', {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11}},
    {'L', {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F}}, {'M', {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11}},
    {'N', {0x11, 0x11, 0x19, 0x15, 0x13, 0x11, 0x11}}, {'O', {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}},
    {'P', {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10}}, {'Q', {0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D}},
    {'R', {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11}}, {'S', {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E}},
    {'T', {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}}, {'U', {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}},
    {'V', {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04}}, {'W', {0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0A}},
    {'X', {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11}}, {'Y', {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04}},
    {'?', {0x0E, 0x11, 0x01, 0x02, 0x04, 0x00, 0x04}},
    {'Z', {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F}},
};


typedef struct { volatile unsigned* pixels; unsigned stride, width, height, color; } Canvas; /* color 0xAABBGGRR */
enum { SCALE = 2, CELL = 6 * SCALE, LINE = 10 * SCALE };

static void rect(const Canvas* c, int x, int y, int w, int h) {
    const int x1 = x + w < (int)c->width ? x + w : (int)c->width, y1 = y + h < (int)c->height ? y + h : (int)c->height;
    int xx, yy;
    for (yy = y; yy < y1; yy++) {
        for (xx = x; xx < x1; xx++) {
            c->pixels[(unsigned)yy * c->stride + (unsigned)xx] = c->color;
        }
    }
}

static void text(const Canvas* c, int x, int y, const char* s) {
    for (; *s != '\0'; s++, x += CELL) {
        const Glyph* g = kFont;
        int i, row, col;
        for (i = 0; i < NUM(kFont); i++) {
            if (kFont[i].c == *s) {
                g = &kFont[i];
            }
        }
        for (row = 0; row < 7; row++) {
            for (col = 0; col < 5; col++) {
                if (g->rows[row] & (0x10 >> col)) {
                    rect(c, x + col * SCALE, y + row * SCALE, SCALE, SCALE);
                }
            }
        }
    }
}

static void draw(void* address, unsigned stride, unsigned width, unsigned height) {
    const Menu* m = sMenu;
    Canvas c = {(volatile unsigned*)address, stride, width, height, 0};
    int i, rows, y;
    const int x0 = 40, y0 = 40, pad = 14, column = 40 * CELL, w = 54 * CELL + 28;
    if (m == NULL) {
        /* while programs of the graphics chip are made, the first time in each place, what needs them is not drawn yet */
        if (sSettings[S_NOTICE].value) {
            static int shown, quiet;
            const int waiting = aurora_vita_shaders_waiting();
            if (waiting > 0) {
                shown = waiting;
                quiet = 0;
            } else if (++quiet > 30) { /* (no flicker between one and the next) */
                shown = 0;
            }
            if (shown > 0) {
                char v[40];
                snprintf(v, sizeof v, "COMPILING SHADERS: %d", shown);
                c.color = 0xff181818;
                rect(&c, 12, (int)height - 34, (int)strlen(v) * CELL + 16, 22);
                c.color = 0xffffffff;
                text(&c, 20, (int)height - 30, v);
            }
        }
        return;
    }
    rows = m->count + m->submenu;
    c.color = 0xff301010;
    rect(&c, x0, y0, w, (rows + 5) * LINE + 2 * pad);
    c.color = 0xff1ac0f2;
    text(&c, x0 + pad, y0 + pad, m->title);
    for (i = 0; i < rows; i++) {
        char v[24] = "CROSS: OPEN";
        y = y0 + pad + (i + 1) * LINE + LINE / 2;
        if (i == sSelected) {
            c.color = 0xff994d33;
            rect(&c, x0 + pad / 2, y - 3, w - pad, LINE);
        }
        c.color = 0xffffffff;
        text(&c, x0 + pad, y, i < m->count ? m->items[i].label : "ADVANCED SETTINGS");
        c.color = 0xff999999;
        if (i < m->count) {
            const Item* it = &m->items[i];
            int k;
            snprintf(v, sizeof v, "%d%%", it->value);
            for (k = 0; it->names != NULL && k < it->count; k++) {
                if (it->values[k] == it->value) {
                    snprintf(v, sizeof v, "%s", it->names[k]);
                }
            }
            if (it->value != it->def) {
                c.color = 0xff66ff66;
            }
        }
        text(&c, x0 + pad + column, y, v);
    }
    y = y0 + pad + (rows + 2) * LINE;
    c.color = 0xffb3b3b3;
    text(&c, x0 + pad, y, m->help);
    text(&c, x0 + pad, y + LINE, m == &kAdvanced ? "D-PAD: CHOOSE AND CHANGE   CIRCLE: BACK" : "D-PAD: CHOOSE AND CHANGE   CIRCLE: CLOSE");
}

/* ------------------------------------------------------------- the pad: once a game frame; 1 when it is the menu's */
int portVitaMenuPad(unsigned buttons) {
    static unsigned prev;
    static int release, held;
    const unsigned pressed = buttons & ~prev;
    unsigned step = pressed;
    const Menu* m = sMenu;
    int rows;
    static int ready;
    if (!ready && seqGetSeq() >= 0) { /* (the game's settings are declared as it starts) */
        ready = 1;
        aurora_vita_overlay_hook = draw;
    }
    apply();
    cheats();
    prev = buttons;
    if (m == NULL) {
        if (release) {
            release = (buttons & (SCE_CTRL_CIRCLE | SCE_CTRL_SQUARE | SCE_CTRL_LEFT | SCE_CTRL_RIGHT | SCE_CTRL_CROSS)) != 0;
            return release;
        }
        if ((buttons & SCE_CTRL_RIGHT) && (buttons & SCE_CTRL_SQUARE) && (pressed & (SCE_CTRL_RIGHT | SCE_CTRL_SQUARE))) {
            sSelected = 0;
            sMenu = &kSettings;
            return 1;
        }
        if ((buttons & SCE_CTRL_LEFT) && (buttons & SCE_CTRL_CIRCLE) && (pressed & (SCE_CTRL_LEFT | SCE_CTRL_CIRCLE))) {
            sSelected = 0;
            sMenu = &kCheats;
            return 1;
        }
        return 0;
    }
    held = (buttons & (SCE_CTRL_UP | SCE_CTRL_DOWN | SCE_CTRL_LEFT | SCE_CTRL_RIGHT)) && pressed == 0 ? held + 1 : 0;
    if (held > 20 && held % 5 == 0) {
        step |= buttons & (SCE_CTRL_UP | SCE_CTRL_DOWN);
    }
    rows = m->count + m->submenu;
    if (step & SCE_CTRL_UP) {
        sSelected = (sSelected + rows - 1) % rows;
    } else if (step & SCE_CTRL_DOWN) {
        sSelected = (sSelected + 1) % rows;
    } else if (pressed & SCE_CTRL_CIRCLE) {
        if (m == &kAdvanced) {
            sSelected = kSettings.count;
            sMenu = &kSettings;
        } else {
            sMenu = NULL;
            release = 1;
            if (sChanged) {
                sChanged = 0;
                saveAll();
            }
        }
    } else if (sSelected == m->count) {
        if (pressed & SCE_CTRL_CROSS) {
            sSelected = 0;
            sMenu = &kAdvanced;
        }
    } else if (pressed & (SCE_CTRL_LEFT | SCE_CTRL_RIGHT | SCE_CTRL_CROSS)) {
        Item* it = &m->items[sSelected];
        int k = 0;
        while (k < it->count && it->values[k] != it->value) {
            k++;
        }
        k = (k + (pressed & SCE_CTRL_LEFT ? it->count - 1 : 1)) % it->count;
        it->value = it->values[k];
        sChanged = 1;
        printf("[menu] %s=%d\n", it->key, it->value);
    }
    return 1;
}

/* ------------------------------------------------------------- at start, before the game */
void portVitaMenuStart(void) {
    load(DATA "/settings.txt", sSettings, S_COUNT, sOther, sizeof sOther);
    load(DATA "/cheats.txt", sCheats, C_COUNT, NULL, 0);
    saveAll(); /* (made at the first start, and with what a new version adds) */
    setenv("TTYD_SHOW_FPS", sSettings[S_FPS].value ? "1" : "0", 1);
    setenv("TTYD_SKIP_INTRO", sSettings[S_SKIP].value ? "1" : "0", 1);
    setenv("TTYD_WIDESCREEN", sSettings[S_SCREEN].value ? "1" : "0", 1);
    if (!sSettings[A_COPIES].value) {
        setenv("TTYD_NO_COPY_OVERLAP", "1", 1);
    }
    if (!sSettings[A_CHARS].value) {
        setenv("TTYD_NO_FAST_MODELS", "1", 1);
        setenv("TTYD_NO_POSE_PLANS", "1", 1);
        setenv("TTYD_NO_PARTS", "1", 1);
    }
    if (!sSettings[A_BATCHES].value) {
        setenv("TTYD_NO_MAP_BATCHES", "1", 1);
    }
    if (!sSettings[A_HITS].value) {
        setenv("TTYD_NO_HIT_TABLE", "1", 1);
    }
    if (!sSettings[A_TEXTURES].value) {
        setenv("TTYD_NO_FAST_TEXTURES", "1", 1);
    }
    if (!sSettings[A_KEPT].value) {
        setenv("TTYD_NO_KEPT_PARTS", "1", 1);
        setenv("TTYD_NO_PAPER_KEEP", "1", 1);
    }
    if (!sSettings[A_MESHES].value) {
        setenv("TTYD_NO_MESHES", "1", 1);
    }
    if (!sSettings[A_CROWD].value) {
        setenv("TTYD_NO_CROWD_BATCHES", "1", 1);
    }
    if (!sSettings[A_SHADOWS].value) {
        setenv("TTYD_NO_SHADOW_BATCHES", "1", 1);
    }
    if (!sSettings[A_MATERIALS].value) {
        setenv("TTYD_NO_XF_FILTER", "1", 1);
        setenv("TTYD_NO_MAP_KEEP", "1", 1);
        setenv("TTYD_NO_POSE_KEEP", "1", 1);
    }
    if (!sSettings[A_NATIVE].value) {
        setenv("TTYD_NO_NATIVE_DRAWS", "1", 1);
    }
    if (!sSettings[A_SOLID].value) {
        setenv("TTYD_NO_SOLID", "1", 1);
    }
    if (!sSettings[A_REMEMBER].value) {
        setenv("TTYD_NO_REMEMBER", "1", 1);
    }
    if (!sSettings[A_PARALLEL].value) {
        setenv("TTYD_NO_PARALLEL", "1", 1);
    }
    if (!sSettings[A_EXTRAS].value) {
        setenv("TTYD_NO_LEAN", "1", 1);
    }
    if (!sSettings[A_SOUND].value) {
        setenv("TTYD_NO_SOUND", "1", 1);
    }
    if (!sSettings[A_THREADS].value) {
        setenv("TTYD_NO_THREADS", "1", 1);
    }
    setenv("TTYD_SET_tactics_extras", "0", 0); /* (Badges and the rest of Paper Cut's in Tactics: their windows are not here) */
    setenv("TTYD_SET_discover_notices", "0", 0); /* (cards on Paper Cut's own menus, which this port does not have) */
    printf("[menu] settings:");
    {
        int i;
        for (i = 0; i < S_COUNT; i++) {
            printf(" %s=%d", sSettings[i].key, sSettings[i].value);
        }
        for (i = 0; i < C_COUNT; i++) {
            if (sCheats[i].value != sCheats[i].def) {
                printf(" (cheat %s=%d)", sCheats[i].key, sCheats[i].value);
            }
        }
    }
    printf("\n");
}
