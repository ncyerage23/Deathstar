/*
 * Death Star -- level header
 * 
 * My weird level struct thing
 * 
 */

#ifndef LEVEL_H
#define LEVEL_H


#define MAX_LEVELS  20

typedef struct level {
    int w, h;
    int id;
    int cx, cy;
    const char* ent_path;
    void (*level_update)(void);
} level;

typedef struct level_control {
    int current_level;
    level arr[MAX_LEVELS];
    int n;
} level_control;

extern level_control lvl_ctrl;
void level_init();
void load_level(int n);
void level_update();
void reset_level();


#endif