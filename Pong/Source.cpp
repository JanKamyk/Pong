#include "pong.h"

int main(int argc, char* argv[]) {

	Pong pong;

	if (pong.init()) {
		pong.gameloop();
	}

	pong.shutdown();

	return 0;
}