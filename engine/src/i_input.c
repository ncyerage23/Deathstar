/*
 * Input -- just some specific keys for now, eventually gamepad
 * 
 * Idk. Very very simple. 
 */

#include "i_input.h"
#include <string.h>

DS_Key scancode_to_key[SDL_NUM_SCANCODES];


bool input_init(dinput* input)
{
    memset(input->key_held, 0, sizeof(input->key_held));
    memset(input->key_pressed, 0, sizeof(input->key_pressed));
    
    
    for (int i = 0; i < SDL_NUM_SCANCODES; i++) { scancode_to_key[i] = DS_KEY_COUNT; }
    
    scancode_to_key[SDL_SCANCODE_UP] = DS_UP;
    scancode_to_key[SDL_SCANCODE_DOWN] = DS_DOWN;
    scancode_to_key[SDL_SCANCODE_LEFT] = DS_LEFT;
    scancode_to_key[SDL_SCANCODE_RIGHT] = DS_RIGHT;
    scancode_to_key[SDL_SCANCODE_X] = DS_X;
    scancode_to_key[SDL_SCANCODE_C] = DS_C;
    scancode_to_key[SDL_SCANCODE_ESCAPE] = DS_ESCAPE;

    
    return true;
}

void input_close(dinput* input)
{
    // nothing to do?
}


bool input_update(dinput* input)
{
    if (!input) return false;

    memset(input->key_pressed, 0, sizeof(input->key_pressed));

    SDL_Event e;
    while (SDL_PollEvent(&e) != 0) {
        if (e.type == SDL_QUIT) {
            return false;
        }

        else if (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) {
            SDL_Scancode sc = e.key.keysym.scancode;

            // if (sc == SDL_SCANCODE_ESCAPE) return false;

            DS_Key key = scancode_to_key[sc];
            if (key != DS_KEY_COUNT) {
                if (e.type == SDL_KEYDOWN && !input->key_held[key]) {
                    input->key_pressed[key] = true;
                    input->key_held[key] = true;
                }
                else if (e.type == SDL_KEYUP) {
                    input->key_held[key] = false;
                }
            }
        }
    }

    return true;
}



