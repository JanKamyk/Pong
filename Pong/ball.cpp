#include "ball.h"


Ball::Ball(Pong* p) {

	pong = p;

	speed = initial_speed;

	pos.x = SCREEN_WIDTH / 2 - size / 2;
	pos.y = SCREEN_HEIGHT / 2 - size / 2;

	vel.x = 1;
	vel.y = 1;

	rect.x = (int)pos.x;
	rect.y = (int)pos.y;
	rect.w = size;
	rect.h = size;
}

void Ball::update(Paddle* l_paddle, Paddle* r_paddle) {

	pos.x = pos.x + vel.x * speed;
	pos.y = pos.y + vel.y * speed;

	if (pos.x < 0) {
		reset();
	}
	else if (pos.x > SCREEN_WIDTH - size) {
		reset();
	}

	collision(l_paddle);
	collision(r_paddle);


	if (pos.y < 0) {
		pos.y = 0;
		vel.y *= (-1);
	}
	else if (pos.y > SCREEN_HEIGHT - size) {
		pos.y = SCREEN_HEIGHT - size;
		vel.y *= (-1);
	}

	rect.x = (int)pos.x;
	rect.y = (int)pos.y;
}

SDL_Rect* Ball::get_rekt() {
	return &rect;
}

void Ball::collision(Paddle* paddle) {

	if (bottom_collision(paddle) or top_collision(paddle)) {
		return;
	}
	
	if (pos.x + size >= paddle->get_pos().x and
		pos.x <= paddle->get_pos().x + paddle->get_rekt()->w and
		pos.y + size >= paddle->get_pos().y and
		pos.y <= paddle->get_pos().y + paddle->get_rekt()->h) {

		vel.x *= (-1);

		int mid_paddle_y = paddle->get_pos().y + paddle->get_rekt()->h / 2;
		int mid_ball_y = pos.x + size / 2;
		int offset_y = mid_paddle_y / 2 - mid_ball_y / 2;

		vel.y -= offset_y * 1.1 / 150.f;

		if (paddle->get_id() == 0) {
			pos.x = paddle->get_pos().x + paddle->get_rekt()->w;
		}
		else if (paddle->get_id() == 1) {
			pos.x = paddle->get_pos().x - size;
		}

		if (speed < max_speed) {
			speed++;
		}
	}
}

bool Ball::bottom_collision(Paddle* paddle) {
	
	bool passed_boundry = false;
	bool collided = false;

	if (paddle->get_id() == 0) {
		passed_boundry = pos.x < size;
	}
	else if (paddle->get_id() == 1) {
		passed_boundry = pos.x > SCREEN_WIDTH - size;
	}
	if (passed_boundry and
		pos.y <= paddle->get_rekt()->y + paddle->get_rekt()->h and
		pos.y + size > paddle->get_rekt()->y + paddle->get_rekt()->h and
		vel.y < 0) {
		pos.y = paddle->get_rekt()->y + paddle->get_rekt()->h + 1;
		vel.y *= (-1);
		rect.y = pos.y;
		collided = true;
	}

	return collided;
}

bool Ball::top_collision(Paddle* paddle) {
	
	bool passed_boundry = false;
	bool collided = false;

	if (paddle->get_id() == 0) {
		passed_boundry = pos.x < size;
	}
	else if (paddle->get_id() == 1) {
		passed_boundry = pos.x > SCREEN_WIDTH - size;
	}
	
	if (passed_boundry and
		pos.y + size >= paddle->get_rekt()->y and
		pos.y < paddle->get_rekt()->y and
		vel.y > 0) {
		pos.y = paddle->get_rekt()->y - size - 1;
		vel.y *= (-1);
		rect.y = pos.y;

		collided = true;
	}

	return collided;
}

void Ball::reset() {

	speed = initial_speed;

	pos.x = SCREEN_WIDTH / 2 - size / 2;
	pos.y = SCREEN_HEIGHT / 2 - size / 2;

	rect.x = (int)pos.x;
	rect.y = (int)pos.y;

	pong->set_gamest_pending();
}
