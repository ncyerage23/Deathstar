/*
 * Death Star Engine -- window header
 * 
 * Main header for window system. "w_" prefix for all window files
 * 
 */

#ifndef W_WINDOW_H
#define W_WINDOW_H

#include "ds_engine_internal.h"

typedef struct dwindow {
    SDL_Window* win;
    bool fullscreen;
    int width;
    int height;
} dwindow;

bool window_init(dwindow* win, const char* title, bool fullscreen, int width, int height);
void window_close(dwindow* win);


#endif