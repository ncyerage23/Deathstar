/*
 * Death Star Engine -- input header
 * 
 * Main header for input system. "i_" prefix for all input files
 * 
 */

#ifndef I_INPUT_H
#define I_INPUT_H

#include "ds_engine_internal.h"
#include "i_input_external.h"

typedef struct dinput {
    bool key_held[DS_KEY_COUNT];
    bool key_pressed[DS_KEY_COUNT];

    SDL_GameController* gamepad;
} dinput;

bool input_init(dinput* input);
void input_close(dinput* input);

bool input_update(dinput* input);


#endif