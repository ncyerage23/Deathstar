/*
 * Death Star -- camera header
 * 
 * The lame ahh camera. I mean, pretty simple right now. Probably
 * more complicated later though.
 * 
 */

#ifndef CAMERA_H
#define CAMERA_H

typedef struct Camera {
    int x, y;
} Camera;

extern Camera cam;

void cam_update();

#endif