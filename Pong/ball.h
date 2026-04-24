#pragma once

#include "paddle.h"
#include "pong.h"


class Ball {

public:
	Ball(class Pong* p);
	void update(Paddle* l_paddle, Paddle* r_paddle);

	SDL_Rect* get_rekt();
	void collision(Paddle* paddle);
	bool bottom_collision(Paddle* paddle);
	bool top_collision(Paddle* paddle);
	void reset();

private:
	int direction = 0;
	int size = 20;
	vec2 pos;
	vec2 vel;
	float speed;
	const int initial_speed = 2.f;
	const int max_speed = 7.f;

	SDL_Rect rect;

	Pong* pong;

};


