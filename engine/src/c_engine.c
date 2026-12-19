/*
 * Engine Source 
 * 
 * Supersystem init/close functions.
 * 
 */

#include "ds_engine.h"
#include "c_control.h"

dcontrol control;

bool engine_init()
{
    bool test;
    
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not be initialized :(\tSDL_Error: %s\n", SDL_GetError());
        return false;
    }

    int imgFlags = IMG_INIT_PNG;
    if ( !(IMG_Init(imgFlags) & imgFlags) ) {
        printf( "SDL Image could not be initialized bro\tSDL Error: %s\n", SDL_GetError() );
        return false;
    }

    if (TTF_Init() < 0) {
        printf( "SDL ttf could not be initialized dawg\tSDL Error: %s\n", TTF_GetError() );
        return false;
    }

    
    test = window_init(
        &control.window,
        "That's No Moon!",
        true,
        0,
        0
    );
    if (!test) return false;
    

    int ww = control.window.width;
    int wh = control.window.height;
    int rlen = (ww > wh) ? wh : ww;

    SDL_Rect copyRect = {
        .x = (ww/2) - (rlen/2),
        .y = (wh/2) - (rlen/2),
        .w = rlen,
        .h = rlen  
    };

    test = renderer_init(
        &control.renderer,
        control.window.win,
        copyRect, 
        SCREEN_WIDTH,
        SCREEN_HEIGHT
    );
    if (!test) return false;


    test = data_init(
        &control.data,
        "assets/images/actors.png",
        "assets/images/tiles.png",
        control.renderer.renderer,
        "assets/maps/map_1.txt"
    );
    if (!test) return false;

    test = input_init(
        &control.input
    );
    if (!test) return false;

    test = clock_init(
        &control.clock,
        45
    );
    if (!test) return false;

    SDL_ShowCursor(SDL_DISABLE);


    control.running = true;

    return true;
}

void engine_close()
{
    renderer_close(&control.renderer);
    window_close(&control.window);
    data_close(&control.data);

    SDL_ShowCursor(SDL_ENABLE);

    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}


