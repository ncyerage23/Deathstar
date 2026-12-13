/*
 * Engine Source -- api
 * 
 * API functions (will probably split up later?)
 * 
 */

#include "c_control.h"

bool button(DS_Key k)
{
    return control.input.key_held[k];
}

bool buttonp(DS_Key k)
{
    return control.input.key_pressed[k];
}


void sprite(int num, int x, int y, bool flipx, bool flipy)
{
    if (num >= ACTOR_SPRITE_COUNT || x >= control.renderer.width || y >= control.renderer.height) return;   
    
    SDL_Rect dst = { x, y, TILE_LEN, TILE_LEN };
    SDL_RendererFlip flip = ( (flipx) ? SDL_FLIP_HORIZONTAL : 0 ) | ( (flipy) ? SDL_FLIP_VERTICAL : 0 );

    SDL_RenderCopyEx(control.renderer.renderer, control.data.actors, &control.data.actor_rects[num], &dst, 0, NULL, flip);
}

void tile(int num, int x, int y)
{
    if (num >= TILE_COUNT || x >= control.renderer.width || y >= control.renderer.height) return;
    
    SDL_Rect dst = { x, y, TILE_LEN, TILE_LEN };
    SDL_RenderCopy(control.renderer.renderer, control.data.tiles, &control.data.tile_rects[num], &dst);
}

void pixel(int x, int y, uint32_t c)
{
    if (x >= control.renderer.width || y >= control.renderer.height) return;
    render_setPixel(&control.renderer, x, y, c);
}

void map()
{
    for (int v = 0; v < 16; v++) {
        for (int u = 0; u < 16; u++) {
            int i = control.data.map[v * 16 + u];
            if (i != 0)
                tile(i, u * 8, v * 8);
        }
    }
}

int mapget(int x, int y)
{
    if (x < 0 || x >= control.renderer.width || y < 0 || y >= control.renderer.height) return -1;

    int xn = x / 8;
    int yn = y / 8;
    return control.data.map[yn * 16 + xn];
}


void load_map(const char* path) {
    data_map_load(&control.data, path);
}


int time()
{
    return clock_getFrame(&control.clock);
}

void quit() {
    control.running = false;
}