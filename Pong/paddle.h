#pragma once

#include "utils.h"

class Paddle {

public:
	Paddle(int i);
	void update();

	vec2 get_pos();
	SDL_Rect* get_rekt();
	int get_id();

	void set_dir(int d);

private:
	bool id;
	int direction = 0;
	int w = 20, h = 150;
	vec2 pos;
	float speed;
	SDL_Rect rect;

};

