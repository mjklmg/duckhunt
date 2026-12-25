#ifndef DUCK_H
#define DUCK_H

#include <raylib.h>

typedef struct {
    Vector2 pos;
    Vector2 vel;
    int frame;
    float anim_timer;
    bool is_shot;
    bool is_dead;
    float die_counter;
    bool is_fallen;
    int color;
} Duck;

void duck_init(Duck *d, Vector2 start_pos, Vector2 start_vel, int color);
void duck_init_random(Duck *duck);
void duck_update(Duck *d, float dt);
void duck_draw(const Duck *d);
bool duck_hit(const Duck *d, Vector2 shot_pos);

#endif
