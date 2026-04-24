#pragma once

#include "paddle.h"
#include "ball.h"

/*
PONG to klasyczna gra 2d, symulująca rozgrywkę w tenis stołowy
Do gry potrzebna jest dwójka graczy (każdy sterujący jedną paletką
Sterowanie:
	-klawisze w/s: sterowanie lewą paletką
	-strzałki góra/dół: sterowanie prawą paletką
	-spacja: włączenie rozgrywki
Uruchamienie gry:
	Należy wejść w folder projektu z kodem (folder nazywa się Sokoban), znaleźć oraz uruchomić plik Pong.exe
Możliwe niedogodności:
	-przy uruchomieniu gry pojawia się konsola, a gra za nią. Należy ją zminimalizować.

*/

enum class gamestates { pending, playing };

class Pong {

public:
	bool init();
	void gameloop();
	void shutdown();

	void set_gamest_pending();

private:
	bool isrunning = true;
	gamestates gamestate = gamestates::pending;

	void handleevents();
	void update();
	void draw();

	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;

	class Paddle* left_paddle;
	class Paddle* right_paddle;
	class Ball* ball;
};

