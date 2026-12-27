/*
 * Input -- just some specific keys for now, eventually gamepad
 * 
 * Idk. Very very simple. 
 */

#include "i_input.h"
#include <string.h>

DS_Key scancode_to_key[SDL_NUM_SCANCODES];

bool gamepad_enabled;
DS_Key gamepad_to_key[SDL_CONTROLLER_BUTTON_MAX];
const int JOYSTICK_DEAD_ZONE = 8000;

static int stick_x;
static int stick_y;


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


    for (int i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++) { gamepad_to_key[i] = DS_KEY_COUNT; }

    gamepad_to_key[SDL_CONTROLLER_BUTTON_DPAD_UP] = DS_UP;
    gamepad_to_key[SDL_CONTROLLER_BUTTON_DPAD_DOWN] = DS_DOWN;
    gamepad_to_key[SDL_CONTROLLER_BUTTON_DPAD_LEFT] = DS_LEFT;
    gamepad_to_key[SDL_CONTROLLER_BUTTON_DPAD_RIGHT] = DS_RIGHT;
    gamepad_to_key[SDL_CONTROLLER_BUTTON_B] = DS_C;
    gamepad_to_key[SDL_CONTROLLER_BUTTON_A] = DS_X;
    gamepad_to_key[SDL_CONTROLLER_BUTTON_Y] = DS_C;
    gamepad_to_key[SDL_CONTROLLER_BUTTON_X] = DS_X;
    gamepad_to_key[SDL_CONTROLLER_BUTTON_START] = DS_ESCAPE;

    stick_x = 0;
    stick_y = 0;

    input->gamepad = NULL;
    gamepad_enabled = false;
    for (int i = 0; i < SDL_NumJoysticks(); i++) {
        if (SDL_IsGameController(i)) {
            input->gamepad = SDL_GameControllerOpen(i);
            gamepad_enabled = input->gamepad != NULL;
            break;
        }
    }

    
    return true;
}

void input_close(dinput* input)
{
    if (input && gamepad_enabled) {
        SDL_GameControllerClose(input->gamepad);
        input->gamepad = NULL;
        gamepad_enabled = false;
    }
}



static void update_stick(dinput* input, int value, int* dir, DS_Key negative, DS_Key positive)
{
    int new_dir = 0;
    if (value < -JOYSTICK_DEAD_ZONE) new_dir = -1;
    else if (value > JOYSTICK_DEAD_ZONE) new_dir = 1;

    // only act on changes, so a resting stick doesn't cancel the arrow keys
    if (new_dir == *dir) return;

    if (*dir != 0) {
        input->key_held[*dir < 0 ? negative : positive] = false;
    }

    if (new_dir != 0) {
        DS_Key key = new_dir < 0 ? negative : positive;
        if (!input->key_held[key]) {
            input->key_pressed[key] = true;
            input->key_held[key] = true;
        }
    }

    *dir = new_dir;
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

        // gamepad events

        else if (gamepad_enabled) {
            if (e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_CONTROLLERBUTTONUP) {
                DS_Key key = gamepad_to_key[e.cbutton.button];
                if (key != DS_KEY_COUNT) {
                    if (e.type == SDL_CONTROLLERBUTTONDOWN && !input->key_held[key]) {
                        input->key_pressed[key] = true;
                        input->key_held[key] = true;
                    }
                    else if (e.type == SDL_CONTROLLERBUTTONUP) {
                        input->key_held[key] = false;
                    }
                }
            }

            else if (e.type == SDL_CONTROLLERAXISMOTION) {
                if (e.caxis.axis == SDL_CONTROLLER_AXIS_LEFTX) {
                    update_stick(input, e.caxis.value, &stick_x, DS_LEFT, DS_RIGHT);
                }
                else if (e.caxis.axis == SDL_CONTROLLER_AXIS_LEFTY) {
                    update_stick(input, e.caxis.value, &stick_y, DS_UP, DS_DOWN);
                }
            }
        }
    }

    return true;
}



