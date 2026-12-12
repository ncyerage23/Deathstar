/*
 * Death Star Engine -- time header
 * 
 * Main header for time system. "t_" prefix for all time files
 * 
 */

#ifndef T_TIME_H
#define T_TIME_H

#include "ds_engine_internal.h"

typedef struct dclock {
    int frame;
    int target_fps;
    double target_frame_time;

    uint64_t start_frame;
    uint64_t end_frame;
} dclock;

bool clock_init(dclock* c, int fps);
void clock_close(dclock* c);

int clock_getFrame(dclock* c);
void clock_startFrame(dclock* c);
void clock_endFrame(dclock* c);


#endif