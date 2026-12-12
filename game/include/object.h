/*
 * Death Star -- object header (may combine w/ enemy one? idk)
 * 
 * Nonmoving objects in a level. Doors, keys, and coins right now.
 * A little rigid, but for now it works, and definitely improves readability
 * over that entlist fiasco.
 */

#ifndef OBJECT_H
#define OBJECT_H

/* ----- OBJECT ----- */
typedef enum {
    KEY,
    DOOR,
    COIN
} ObjectType;

typedef struct object {
    int id;
    ObjectType obj_type;
    bool shown;
    int tile;
    int x, y;
    int w, h;
} object;


/* ----- OBJECT LIST ----- */
#define MAX_OBJECTS  10

typedef struct object_list {
    object arr[MAX_OBJECTS];
    int n;
} object_list;

extern object_list obj_list;
void objlist_draw();
void objlist_clear();

int spawn_object(ObjectType type, int x, int y, bool shown);     // returns object ID. 
void objlist_setShown(int obj_id, bool shown);
object* objlist_get(int obj_id);
int objlist_checkCollision();


#endif

