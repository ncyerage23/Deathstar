/*
 * Death Star -- game header
 * 
 * Probably only need one of these, ngl, but yeah.  
 * 
 */

#ifndef DEATHSTAR_H
#define DEATHSTAR_H

#include "ds_engine.h"

/* ----- GLOBALS ----- */
#define GRAVITY     0.3
extern bool has_key;
extern bool has_coin;

/* ----- PLAYER ----- */
typedef enum {
    IDLE,
    RUNNING,
    JUMPING,
    FALLING,
    LANDED,
} PlayerState;

typedef struct player {
    float x, y;
    float dx, dy;

    int w, h;
    int sprite;

    PlayerState state;
    bool right;

    int anim;
} player;

extern player p;
void player_init();
void player_update();
void player_draw();

void debug_view();


/* ----- LEVEL ----- */
#define MAX_LEVELS  20

void level_zero_update();
void level_one_update();
void level_two_update();
void level_end_update();
void level_spikes_update();
void level_scroll_update();
void level_gate_update();
void level_tower_update();


typedef struct level {
    int w, h;
    int id;
    int cx, cy;
    const char* ent_path;
    void (*level_update)(void);
} level;

typedef struct level_control {
    int current_level;
    level arr[MAX_LEVELS];
    int n;
} level_control;

extern level_control lvl_ctrl;
void level_init();
void load_level(int n);
void level_update();
void reset_level();


/* ----- GAME MODE ----- */
typedef enum {
    START,
    INTRO,
    WIN,
    LOSE,
    PLAY,
    PAUSE
} GameMode;

extern GameMode current_gm;


/* ----- CAMERA ----- */
typedef struct Camera {
    int x, y;
} Camera;

extern Camera cam;


/* ----- GAME INTRO ----- */
extern bool to_intro;
extern float ipx, ipy;
extern float iex, iey;

void start_intro();
void intro_update();
void intro_draw();

#endif