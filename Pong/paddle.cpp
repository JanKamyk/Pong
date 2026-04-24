#include "paddle.h"

Paddle::Paddle(int i) {

	id = i;

	speed = 20.f;

	if (id == 0) {
		pos.x = 0;
		
	}
	else if (id == 1) {
		pos.x = SCREEN_WIDTH - w;
	}
	else {
		pos.x = 0;
	}

	pos.y = SCREEN_HEIGHT / 2 - h / 2;

	rect.x = (int)pos.x;
	rect.y = (int)pos.y;
	rect.w = w;
	rect.h = h;
}

void Paddle::update() {

	pos.y = pos.y + speed * direction;

	if (pos.y < 0) {
		pos.y = 0;
	}
	else if (pos.y > SCREEN_HEIGHT - h) {
		pos.y = SCREEN_HEIGHT - h;
	}

	rect.y = pos.y;
}

SDL_Rect* Paddle::get_rekt() {

	return &rect;

}

void Paddle::set_dir(int d) {

	direction = d;
}

vec2 Paddle::get_pos() {
	return pos;
}

int Paddle::get_id() {
	return id;
}



