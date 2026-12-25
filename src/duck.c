#include "duck.h"
#include "render.h"


#define DUCK_COLS 13
#define DUCK_ROWS 3
#define DUCK_FLY_START 0
#define DUCK_FLY_FRAMES 3
#define DUCK_ANIM_TIME 0.12f

bool duck_hit(const Duck *d, Vector2 shot_pos) {
    Rectangle hitbox = {d->pos.x, d->pos.y, 24, 24};
    return CheckCollisionPointRec(shot_pos, hitbox);
}

void duck_init(Duck *d, Vector2 pos, Vector2 vel, int color) {
    d->pos = pos;
    d->vel = vel;
    d->frame = 0;
    d->anim_timer = 0.0f;
    d->is_shot = false;
    d->is_dead = false;
    d->die_counter = 0;
    d->is_fallen = false;
    d->color = color;
}

void duck_init_random(Duck *d) {
    int color       = GetRandomValue(0, 2);
    bool spawn_left = GetRandomValue(0, 1) == 0;

    Vector2 pos = {
        spawn_left ? 0.0f : (float)WIN_WIDTH,
        (float)GetRandomValue(0, WIN_HEIGHT)
    };

    int min_speed = 0;
    int max_speed = 0;

    switch (color) {
        case 0:
        default:
            min_speed = 150;
            max_speed = 399;
            break;
        case 1:
            min_speed = 400;
            max_speed = 699;
            break;
        case 2:
            min_speed = 700;
            max_speed = 999;
            break;
    }

    float speed_x = (float)GetRandomValue(min_speed, max_speed) / 10.0f;
    float speed_y = (float)GetRandomValue(min_speed, max_speed) / 10.0f;
    float sign_y  = GetRandomValue(0, 1) == 0 ? 1.0f : -1.0f;

    Vector2 vel = {
        spawn_left ? speed_x : -speed_x,
        sign_y * speed_y
    };

    duck_init(d, pos, vel, color);
}

void duck_update(Duck *d, float dt) {
    //proste latanie odbijanie sie od krawedzi
    
    if(d->is_shot && !d->is_dead) {
        d->vel.x = 0;
        d->vel.y = 0;
        d->die_counter += dt;
        if (d->die_counter > 30 * dt) {
          d->is_dead = true;
        }
    }
    
    if (d->is_dead) {
        if (d->vel.y < 30.0f) {
          d->vel.y = 30.0f;
        }
        d->vel.y *= 1.03f;
    }
    
    d->pos.x += d->vel.x * dt;
    d->pos.y += d->vel.y * dt;

    if (d->pos.x < 0.0f) {
        d->pos.x = 0.0f;
        d->vel.x *= -1;
    } else if (d->pos.x + 16 > WIN_WIDTH) {
        d->pos.x = WIN_WIDTH - 16;
        d->vel.x *= -1;
    }
    if (d->pos.y < 0.0f) {
        d->pos.y = 0.0f;
        d->vel.y *= -1;
    } else if (d->pos.y + 16 > WIN_HEIGHT && !d->is_dead) {
        d->pos.y = WIN_HEIGHT - 16;
        d->vel.y *= -1;
    }
    
    if (d->is_dead && d->pos.y - 500 > WIN_HEIGHT) {
        d->is_fallen = true;
    }


    d->anim_timer += dt;
    if (d->anim_timer >= DUCK_ANIM_TIME) {
        d->anim_timer = 0.0f;
        d->frame = (d->frame + 1) % DUCK_FLY_FRAMES;
    }
}

void duck_draw(const Duck *d) {
    Texture2D tex = render_get_assets()->duck;
    float frame_w = (float)tex.width / DUCK_COLS;
    float frame_h = (float)tex.height / DUCK_ROWS;

    float x_flip = (d->vel.x < 0.0f) ? -1.0f : 1.0f;
    
    int anim_start = DUCK_FLY_START;
    int frame_override = d->frame;
    
    if (d->is_shot && !d->is_dead) {
        anim_start += 9.0f;
        frame_override = 0;
    }
    
    if (d->is_dead) {
        anim_start += 10.0f;
    }
    

    Rectangle src = {
        (anim_start + frame_override) * frame_w,
        d->color * frame_h,
        frame_w * x_flip,
        frame_h
    };

    DrawTextureRec(tex, src, d->pos, WHITE);
}
