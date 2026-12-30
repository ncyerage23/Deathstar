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

/* ----- DEBUG ----- */
void debug_view();


/* ----- LEVEL UPDATE FUNCTIONS ----- */
void level_zero_update();
void level_one_update();
void level_two_update();
void level_end_update();
void level_spikes_update();
void level_scroll_update();
void level_gate_update();
void level_tower_update();
void level_test_update();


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


/* ----- GAME INTRO ----- */
extern bool to_intro;
extern float ipx, ipy;
extern float iex, iey;

void start_intro();
void intro_update();
void intro_draw();

#endif