/*
 * Death Star Engine -- renderer header
 * 
 * Main header for renderer system. "r_" prefix for all renderer files
 * 
 */

#ifndef R_RENDERER_H
#define R_RENDERER_H

#include "ds_engine_internal.h"
#include "ds_external.h"

typedef struct drenderer {
    bool rendering;

    SDL_Renderer* renderer;
    SDL_Rect copyRect;

    SDL_Texture* render_layer[LAYER_COUNT];
    RenderLayer current_layer;

    int width, height;

    TTF_Font* font;
} drenderer;


// initialize/close a drenderer struct
bool renderer_init(drenderer* r, SDL_Window* w, SDL_Rect copyRect, int width, int height);
void renderer_close(drenderer* r);


// toggle rendering mode
void render_start(drenderer* r);
void render_end(drenderer* r);


// switch current rendering layer
void render_layer(drenderer* r, RenderLayer l);


// draw a rect (rect -> empty, rectF -> filled)
void render_rect(drenderer* r, SDL_Rect* rct, uint32_t c);
void render_rectF(drenderer* r, SDL_Rect* rct, uint32_t c);


// draw a line
void render_line(drenderer* r, int x1, int y1, int x2, int y2, uint32_t c);


// set/get pixel on current layer (getPixel_layer returns pixel value on any layer)
void render_setPixel(drenderer* r, int x, int y, uint32_t c);
uint32_t render_getPixel(drenderer* r, int x, int y, RenderLayer l);


// render text to current layer
void render_text(drenderer* r, const char* str, uint32_t c, int x, int y, bool nolayer);


// (not done yet) render sprite, map, or tile (will need data struct or something)
void render_sprite();
void render_tile();
void render_map();


#endif