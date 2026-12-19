/*
 * Death Star Engine -- control header
 * 
 * Main header for control system "c_" prefix
 * 
 */

#ifndef C_CONTROL_H
#define C_CONTROL_H

#include "ds_engine_internal.h"
#include "ds_external.h"
#include "r_renderer.h"
#include "d_data.h"
#include "i_input.h"
#include "t_time.h"
#include "w_window.h"


typedef struct control {
    bool running;
    int current_room;    

    dwindow window;
    drenderer renderer;
    ddata data;
    dinput input;
    dclock clock;
} dcontrol;

extern dcontrol control;

bool engine_init();
void engine_close();



#endif
