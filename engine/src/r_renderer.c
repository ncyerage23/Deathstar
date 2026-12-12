/*
 * Death Star -- renderer
 * 
 * Yuh. Just the renderer stuff. Pretty simple.
 * 
*/

#include "r_renderer.h"

const int GAME_WIDTH = 128;
const int GAME_HEIGHT = 128;


/* ----- INIT/CLOSE ----- */
bool renderer_init(drenderer* r, SDL_Window* w, SDL_Rect copyRect)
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


    r->game_texture = SDL_CreateTexture(
        r->renderer, 
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        GAME_WIDTH,
        GAME_HEIGHT
    );

    if (r->game_texture == NULL) {
        printf( "Game Texture could not be initialized.\tSDL Error: %s\n", SDL_GetError());
        return false;
    }

    r->game_width = GAME_WIDTH;
    r->game_height = GAME_HEIGHT;

    r->copyRect = copyRect;

    return true;
}

void renderer_close(drenderer* r)
{
    SDL_DestroyTexture(r->game_texture);
    r->game_texture = NULL;

    SDL_DestroyRenderer(r->renderer);
    r->renderer = NULL;
}


/* ----- START/FINISH RENDERING ----- */
void render_start(drenderer* r)
{   
    SDL_SetRenderDrawColor(r->renderer, 27, 27, 27, 0xff);      // for now at least, to differentiate the game from the rest of the screen
    SDL_RenderClear(r->renderer);

    SDL_SetRenderTarget(r->renderer, r->game_texture);
    SDL_SetRenderDrawColor(r->renderer, 0, 0, 0, 0xff);
    SDL_RenderClear(r->renderer);
}


void render_end(drenderer* r)
{
    SDL_SetRenderTarget(r->renderer, NULL);
    SDL_RenderCopy(r->renderer, r->game_texture, NULL, &r->copyRect);

    SDL_RenderPresent(r->renderer);
}