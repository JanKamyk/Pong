#include "pong.h"

bool Pong::init() {

	if (SDL_Init(SDL_INIT_VIDEO) != 0) {
		return false;
	}

	window = SDL_CreateWindow("PONG", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 640, 0);
	if (!window) {
		return false;
	}

	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	if (!renderer) {
		return false;
	}

	left_paddle = new Paddle(0);
	right_paddle = new Paddle(1);
	ball = new Ball(this);

	return true;
}

void Pong::gameloop() {
	while (isrunning) {
		handleevents();
		update();
		draw();
	}
}

void Pong::shutdown() {
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

}

void Pong::handleevents() {

	SDL_Event event;

	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_QUIT) {
			isrunning = false;
		}
		
	}

	const Uint8* keystates = SDL_GetKeyboardState(NULL);

	if (keystates[SDL_SCANCODE_ESCAPE]) {
		isrunning = false;
	}

	if (gamestate == gamestates::pending) {
		if (keystates[SDL_SCANCODE_SPACE]) {
			gamestate = gamestates::playing;
		}
		return;
	}

	left_paddle->set_dir(0);
	if (keystates[SDL_SCANCODE_W]) {
		left_paddle->set_dir(-1);
	}
	if (keystates[SDL_SCANCODE_S]) {
		left_paddle->set_dir(1);
	}
	
	right_paddle->set_dir(0);
	if (keystates[SDL_SCANCODE_UP]) {
		right_paddle->set_dir(-1);
	}
	if (keystates[SDL_SCANCODE_DOWN]) {
		right_paddle->set_dir(1);
	}
}

void Pong::update() {

	if (gamestate == gamestates::pending) {
		return;
	}

	left_paddle->update();
	right_paddle->update();

	ball->update(left_paddle, right_paddle);

}

void Pong::draw() {

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

	SDL_RenderClear(renderer);

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderFillRect(renderer, left_paddle->get_rekt());
	SDL_RenderFillRect(renderer, right_paddle->get_rekt());

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderFillRect(renderer, ball->get_rekt());

	SDL_RenderPresent(renderer);
}

void Pong::set_gamest_pending() {
	gamestate = gamestates::pending;
}
