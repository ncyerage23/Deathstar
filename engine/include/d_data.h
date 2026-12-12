/*
 * Death Star Engine -- data header
 * 
 * Main header for renderer system. "d_" prefix for all data files
 * 
 */

#ifndef D_DATA_H
#define D_DATA_H

#include "ds_engine_internal.h"

#define TILE_LEN            8
#define SHEET_ROW           4
#define ACTOR_SPRITE_COUNT  20
#define TILE_COUNT          13

typedef struct ddata {
    SDL_Texture* actors;
    SDL_Texture* tiles;

    SDL_Rect actor_rects[ACTOR_SPRITE_COUNT];
    SDL_Rect tile_rects[TILE_COUNT];

    int map[16 * 16];
} ddata;

bool data_init(ddata* data, const char* actor_path, const char* tile_path, SDL_Renderer* renderer, const char* map_path);
void data_close(ddata* data);

bool data_map_load(ddata* data, const char* path);



#endif