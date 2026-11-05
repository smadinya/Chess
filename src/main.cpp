#include <iostream>
#include <raylib.h>
#include "ship.h"

int main() {
	const int screenWidth = 1350;
	const int screenHeight = 1050;

	InitWindow(screenWidth, screenHeight, "Asteroids");
	SetTargetFPS(60);

	Ship ship;
	ship.pos = { screenWidth / 2.0f, screenHeight / 2.0f };
	ship.rotation = 0.0f;

	while(!WindowShouldClose()) {
		float dt = GetFrameTime();
		ship.Update(dt, screenWidth, screenHeight);

		BeginDrawing();

			ClearBackground(BLACK);
			ship.Draw();
			

		EndDrawing();
	}

	CloseWindow();

}