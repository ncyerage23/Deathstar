/*
 * Death Star Engine -- renderer header
 * 
 * Main header for renderer system. "r_" prefix for all renderer files
 * 
 */

#ifndef R_RENDERER_H
#define R_RENDERER_H

#include "ds_engine_internal.h"

typedef struct drenderer {
    SDL_Renderer* renderer;
    SDL_Texture* game_texture;
    int game_width;
    int game_height;
    SDL_Rect copyRect;
} drenderer;

bool renderer_init(drenderer* r, SDL_Window* w, SDL_Rect copyRect);
void renderer_close(drenderer* r);

void render_start(drenderer* r);
void render_end(drenderer* r);


#endif