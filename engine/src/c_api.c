/*
 * Engine Source -- api
 * 
 * API functions (will probably split up later?)
 * 
 */

#include "ds_engine.h"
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
    // if (num >= ACTOR_SPRITE_COUNT || x >= control.renderer.width || y >= control.renderer.height) return;   
    
    SDL_Rect dst = { x, y, TILE_LEN, TILE_LEN };
    SDL_RendererFlip flip = ( (flipx) ? SDL_FLIP_HORIZONTAL : 0 ) | ( (flipy) ? SDL_FLIP_VERTICAL : 0 );

    SDL_RenderCopyEx(control.renderer.renderer, control.data.actors, &control.data.actor_rects[num], &dst, 0, NULL, flip);
}

void tile(int num, int x, int y)
{
    // if (num >= TILE_COUNT || x >= control.renderer.width || y >= control.renderer.height) return;
    
    SDL_Rect dst = { x, y, TILE_LEN, TILE_LEN };
    SDL_RenderCopy(control.renderer.renderer, control.data.tiles, &control.data.tile_rects[num], &dst);
}

void pixel(int x, int y, uint32_t c)
{
    // if (x >= control.renderer.width || y >= control.renderer.height) return;
    render_setPixel(&control.renderer, x, y, c);
}

void map()
{
    droom* room = &control.data.room_list[control.current_room];
    for (int v = 0; v < 16; v++) {
        for (int u = 0; u < 16; u++) {
            int i = room->layout[v * room->w + u];
            if (i != 0)
                tile(i, u * 8, v * 8);
        }
    }
}

void map2(int x, int y)
{
    droom* room = &control.data.room_list[control.current_room];

    int start_x = x / 8;
    int start_y = y / 8;

    int off_x = -(x % 8);
    int off_y = -(y % 8);

    for (int v = 0; v < 17; v++) {
        for (int u = 0; u < 17; u++) {
            int tx = start_x + u;
            int ty = start_y + v;

            if (tx >= room->w || ty >= room->h) continue;

            int i = room->layout[ty * room->w + tx];
            if (i != 0)
                tile(i, off_x + u * 8, off_y + v * 8);
        }
    }
}

int mapget(int x, int y)
{
    int room = control.current_room;
    int mw = control.data.room_list[room].w;
    int mh = control.data.room_list[room].h;

    if (x < 0 || x >= mw*8 || y < 0 || y >= mh*8) return -1;
    int xn = x / 8;
    int yn = y / 8;

    return control.data.room_list[control.current_room].layout[yn * mw + xn];
}

void set_room(int i)
{
    if (i < control.data.room_count) 
        control.current_room = i;
}


int time()
{
    return clock_getFrame(&control.clock);
}

void quit() {
    control.running = false;
}


void layer(RenderLayer l)
{
    render_layer(&control.renderer, l);
}

uint32_t pget(int x, int y, RenderLayer l)
{
    if (x >= control.renderer.width || y >= control.renderer.height) return 0;  
    return render_getPixel(&control.renderer, x, y, l);
}


SDL_Rect ds_to_sdl_rect(DS_Rect* r)
{
    return (SDL_Rect){
        .x = r->x,
        .y = r->y,
        .w = r->w,
        .h = r->h
    };
}

void rect(DS_Rect* r, uint32_t c)
{
    SDL_Rect rct = ds_to_sdl_rect(r);
    render_rect(&control.renderer, &rct, c);
}

void rectF(DS_Rect* r, uint32_t c)
{
    SDL_Rect rct = ds_to_sdl_rect(r);
    render_rectF(&control.renderer, &rct, c);
}

void line(int x1, int y1, int x2, int y2, uint32_t c)
{
    render_line(&control.renderer, x1, y1, x2, y2, c);
}


void text(const char* str, int x, int y, uint32_t c, bool nolayer)
{
    render_text(&control.renderer, str, c, x, y, nolayer);
}


void splash(int n, int x, int y)
{
    if (n < control.data.splash_count) {
        int w, h;
        SDL_QueryTexture(control.data.splash_list[n], NULL, NULL, &w, &h);
        SDL_Rect rct = { x, y, w, h };
        SDL_RenderCopy(control.renderer.renderer, control.data.splash_list[n], NULL, &rct);
    }
}


// I made this one! The other one is simpler though
void splash_wrap2(int n, int x, int y)
{
    if (n >= control.data.splash_count) return;

    int sw, sh;
    SDL_QueryTexture(control.data.splash_list[n], NULL, NULL, &sw, &sh);
    
    int rh = control.data.room_list[control.current_room].h * 8;

    int cw = SCREEN_WIDTH;
    int ch = SCREEN_HEIGHT;

    int cx = x;
    int cy = y;


    int mod1 = cx % cw;
    int mod2 = (rh - cy) % ch;


    int x1 = 0;
    int w1 = cw - mod1;
    int x2 = cw - mod1;
    int w2 = mod1;

    int y1 = 0;
    int h1 = mod2;
    int y2 = mod2;
    int h2 = ch - mod2;

    SDL_Rect q1 = { x1, y1, w1, h1 };    // top left
    SDL_Rect q2 = { x2, y1, w2, h1 };    // top right
    SDL_Rect q3 = { x1, y2, w1, h2 };    // bottom left
    SDL_Rect q4 = { x2, y2, w2, h2 };    // bottom right

    SDL_Rect s1 = { sw - w1, sh - h1, w1, h1 };
    SDL_Rect s2 = { 0, sh - h1, sw - x2, h1 };
    SDL_Rect s3 = { sw - w1, 0, w1, h2 };
    SDL_Rect s4 = { 0, 0, sw - x2, h2 };

    SDL_RenderCopy(control.renderer.renderer, control.data.splash_list[n], &s1, &q1);
    SDL_RenderCopy(control.renderer.renderer, control.data.splash_list[n], &s2, &q2);
    SDL_RenderCopy(control.renderer.renderer, control.data.splash_list[n], &s3, &q3);
    SDL_RenderCopy(control.renderer.renderer, control.data.splash_list[n], &s4, &q4);

}


void splash_wrap(int n, int x, int y)
{
    if (n >= control.data.splash_count) return;
    
    int sw, sh;
    SDL_QueryTexture(control.data.splash_list[n], NULL, NULL, &sw, &sh);

    int rh = control.data.room_list[control.current_room].h * 8;

    int ox = x % sw;
    int oy = (rh - y) % sh;

    for (int dy = oy - sh; dy < SCREEN_HEIGHT; dy += sh) {
        for (int dx = -ox; dx < SCREEN_WIDTH; dx += sw) {
            SDL_Rect dst = { dx, dy, sw, sh };
            SDL_RenderCopy(control.renderer.renderer, control.data.splash_list[n], NULL, &dst);
        }
    }
}