/*
 * Death Star -- renderer
 * 
 * Yuh. Just the renderer stuff. Pretty simple.
 * 
*/

#include "r_renderer.h"


/* ----- INIT/CLOSE ----- */
bool renderer_init(drenderer* r, SDL_Window* w, SDL_Rect copyRect, int width, int height)
{
    if ( !(SDL_WasInit(SDL_INIT_VIDEO) & SDL_INIT_VIDEO) ) {
        printf("SDL was not initialized.\n");
        return false;
    }
    
    r->renderer = SDL_CreateRenderer(
        w, 
        -1, 
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    
    if (r->renderer == NULL) {
        printf( "Renderer could not be initialized :(\tSDL_Error: %s\n", SDL_GetError() );
        return false;
    }


    r->rendering = false;
    r->current_layer = LAYER_BACKGROUND;
    r->copyRect = copyRect;
    r->width = width;
    r->height = height;

    for (int i = 0; i < LAYER_COUNT; i++) {
        r->render_layer[i] = SDL_CreateTexture(
            r->renderer,
            SDL_PIXELFORMAT_RGBA8888,
            SDL_TEXTUREACCESS_TARGET,
            width, 
            height
        );

        if (r->render_layer[i] == NULL) {
            printf("Render Layer %d could not be initialized. SDL Error: %s\n", i, SDL_GetError());
            return false;
        }

        SDL_SetTextureBlendMode(r->render_layer[i], SDL_BLENDMODE_BLEND);
    }


    r->font = TTF_OpenFont("assets/misc/testfont.ttf", 16);
    if (!r->font) {
        printf("Font Error: %s\n", TTF_GetError());
        return false;
    }

    return true;
}

void renderer_close(drenderer* r)
{
    if (!r) return;
    
    for (int i = 0; i < LAYER_COUNT; i++) {
        SDL_DestroyTexture(r->render_layer[i]);
        r->render_layer[i] = NULL;
    }

    TTF_CloseFont(r->font);

    SDL_DestroyRenderer(r->renderer);
    r->renderer = NULL;
}


/* ----- START/FINISH RENDERING ----- */
void render_start(drenderer* r)
{   
    if (!r || r->rendering) return;
    
    r->rendering = true;

    SDL_SetRenderDrawColor(r->renderer, 27, 27, 27, 0xff);
    SDL_RenderClear(r->renderer);

    SDL_SetRenderDrawColor(r->renderer, 0, 0, 0, 0);
    for (int i = 0; i < LAYER_COUNT; i++) {
        SDL_SetRenderTarget(r->renderer, r->render_layer[i]);
        SDL_RenderClear(r->renderer);
    }
}


void render_end(drenderer* r)
{
    if (!r || !r->rendering) return;
    
    SDL_SetRenderTarget(r->renderer, NULL);

    SDL_SetRenderDrawColor(r->renderer, 0, 0, 0, 0xff);
    SDL_RenderFillRect(r->renderer, &r->copyRect);
    
    for (int i = 0; i < LAYER_COUNT; i++)
        SDL_RenderCopy(r->renderer, r->render_layer[i], NULL, &r->copyRect);

    SDL_RenderPresent(r->renderer);

    r->rendering = false;
}


void render_layer(drenderer* r, RenderLayer l)
{
    if (!r || !r->rendering) return;

    SDL_SetRenderTarget(r->renderer, r->render_layer[l]);
    SDL_SetRenderDrawColor(r->renderer, 0, 0, 0, 0);
    SDL_RenderClear(r->renderer);
    r->current_layer = l;
}


/* ----- SIMPLE DRAW FUNCTIONS ----- */
void set_color(drenderer* r, uint32_t c)
{
    uint8_t rr, g, b, a;
    rr = (c >> 24) & 0xff;
    g = (c >> 16) & 0xff;
    b = (c >> 8) & 0xff;
    a = c & 0xff;
    SDL_SetRenderDrawColor(r->renderer, rr, g, b, a);
}

void render_rect(drenderer* r, SDL_Rect* rct, uint32_t c)
{
    if (!r || !r->rendering) return;
    
    set_color(r, c);
    SDL_RenderDrawRect(r->renderer, rct);
}


void render_rectF(drenderer* r, SDL_Rect* rct, uint32_t c)
{
    if (!r || !r->rendering) return;
    
    set_color(r, c);
    SDL_RenderFillRect(r->renderer, rct);
}


void render_setPixel(drenderer* r, int x, int y, uint32_t c)
{
    if (!r || !r->rendering) return;

    void* pixels;
    int pitch;
    SDL_LockTexture(r->render_layer[r->current_layer], NULL, &pixels, &pitch);

    uint32_t* row = (uint32_t*)((uint8_t*)pixels + y * pitch);
    row[x] = c;

    SDL_UnlockTexture(r->render_layer[r->current_layer]);
}


uint32_t render_getPixel(drenderer* r, int x, int y, RenderLayer l)
{
    if (!r) return 0;

    void* pixels;
    int pitch;
    SDL_LockTexture(r->render_layer[l], NULL, &pixels, &pitch);

    uint32_t* row = (uint32_t*)((uint8_t*)pixels + y * pitch);
    uint32_t out = row[x];
    
    SDL_UnlockTexture(r->render_layer[l]);

    return out;
}

void render_line(drenderer* r, int x1, int y1, int x2, int y2, uint32_t c)
{
    if (!r || !r->rendering) return;

    set_color(r, c);
    SDL_RenderDrawLine(r->renderer, x1, y1, x2, y2);
}



void render_text(drenderer* r, const char* str, uint32_t c, int x, int y)
{
    if (!r || !r->rendering) return;

    SDL_SetRenderTarget(r->renderer, NULL);

    uint8_t rr, g, b, a;
    rr = (c >> 24) & 0xff;
    g = (c >> 16) & 0xff;
    b = (c >> 8) & 0xff;
    a = c & 0xff;
    SDL_Color col = {rr, g, b, a};

    SDL_Surface* surf = TTF_RenderUTF8_Solid(
        r->font,
        str,
        col
    );

    SDL_Texture* tex = SDL_CreateTextureFromSurface(r->renderer, surf);
    SDL_Rect dst = { x, y, surf->w, surf->h };
    SDL_RenderCopy(r->renderer, tex, NULL, &dst);
    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);

    SDL_SetRenderTarget(r->renderer, r->render_layer[r->current_layer]);
}