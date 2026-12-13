/*
 * Death Star Engine -- main header
 * 
 * 
*/


#ifndef DS_ENGINE_H
#define DS_ENGINE_H


/* ----- INCLUDES ----- */
#include <stdio.h>
#include <stdbool.h>
#include "i_input_external.h"
#include "ds_external.h"
#include <stdint.h>


/* ----- INPUT ----- */
bool button(DS_Key k);
bool buttonp(DS_Key k);


/* ----- RENDERING ----- */
void sprite(int num, int x, int y, bool flipx, bool flipy);
void tile(int num, int x, int y);
void pixel(int x, int y, uint32_t c);
void map();


/* ----- DATA ----- */
int mapget(int x, int y);
void load_map(const char* path);

int time();
void quit();

// game code has to implement these
void game_init();
void game_update();
void game_draw();


#endif