#include "game.h"
#include "render.h"
#include "input.h"
#include "duck.h"

static GameState state;
static Duck duck;

void draw_crosshair(void) {
	Texture2D tex = render_get_assets()->crosshair;
	Vector2 mouse = input_mouse_pos();
	Vector2 pos = {
		mouse.x - tex.width * 0.5f,
		mouse.y - tex.width * 0.5f
	};
	DrawTextureV(tex, pos, WHITE);
}

void game_set_state(GameState state) {
	state = state;
}

void game_init(void) {
	state = STATE_PLAYING;
	duck_init_random(&duck);
	HideCursor();
}

void game_update(float dt) {
	duck_update(&duck, dt);
	if (duck.is_fallen) {
	    duck_init_random(&duck);
	}
	if (input_shoot_pressed()) {
		if (duck_hit(&duck, input_mouse_pos())) {
		        duck.is_shot = true;
			TraceLog(LOG_INFO, "HIT!");
		}
	}
}

void game_draw(void) {
	render_begin();
	DrawTexture(render_get_assets()->background, 0, 0, WHITE);
	duck_draw(&duck);
	draw_crosshair();
	render_end();
}

void game_close(void) {
	ShowCursor();
}
