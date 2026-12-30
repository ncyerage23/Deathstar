/*
 * Death Star Engine -- main header
 * 
 * 
*/


#ifndef DS_ENGINE_H
#define DS_ENGINE_H


/* ----- INCLUDES/DEFINES ----- */
#include <stdio.h>
#include <stdbool.h>
#include "i_input_external.h"
#include "ds_external.h"
#include <stdint.h>


/* ----- INPUT ----- */
bool button(DS_Key k);
bool buttonp(DS_Key k);


/* ----- RENDERING ----- */
void layer(RenderLayer l);

void sprite(int num, int x, int y, bool flipx, bool flipy);
void tile(int num, int x, int y);
void pixel(int x, int y, uint32_t c);
void map();
void map2(int x, int y);

uint32_t pget(int x, int y, RenderLayer l);

typedef struct DS_Rect {
    int x, y;
    int w, h;
} DS_Rect;

void rect(DS_Rect* r, uint32_t c);
void rectF(DS_Rect* r, uint32_t c);
void line(int x1, int y1, int x2, int y2, uint32_t c);

void text(const char* str, int x, int y, uint32_t c, bool nolayer);

void splash(int n, int x, int y);
void splash_wrap(int n, int x, int y);


/* ----- DATA ----- */
int mapget(int x, int y);
void set_room(int i);

int time();
void quit();

// game code has to implement these
void game_init();
void game_update();
void game_draw();


#endif