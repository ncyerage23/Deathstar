/*
 * Death Star -- window
 * 
 * Yuh. Just the window stuff. Pretty simple.
 * 
*/

#include "w_window.h"

bool window_init(dwindow* win, const char* title, bool fullscreen, int width, int height)
{
    if ( !(SDL_WasInit(SDL_INIT_VIDEO) & SDL_INIT_VIDEO) ) {
        printf("SDL was not initialized.\n");
        return false;
    }

    if (fullscreen) {
        win->win = SDL_CreateWindow(
            title,
            SDL_WINDOWPOS_UNDEFINED,
            SDL_WINDOWPOS_UNDEFINED,
            0,
            0,
            SDL_WINDOW_FULLSCREEN_DESKTOP
        );
    }

    else {
        win->win = SDL_CreateWindow(
            title,
            SDL_WINDOWPOS_UNDEFINED,
            SDL_WINDOWPOS_UNDEFINED,
            width,
            height,
            SDL_WINDOW_SHOWN
        );
    }

    if (win->win == NULL) {
        printf("SDL Window could not be initialized.\tSDL Error: %s\n", SDL_GetError());
        return false;
    }


    if (fullscreen) {
        win->fullscreen = true;
        int w, h;
        SDL_GetWindowSize(win->win, &w, &h);
        win->width = w;
        win->height = h;
    }

    else {
        win->fullscreen = false;
        win->width = width;
        win->height = height;
    }

    return true;
}


void window_close(dwindow* win)
{
    SDL_DestroyWindow(win->win);
    win->win = NULL;
}