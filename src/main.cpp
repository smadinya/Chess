#include <iostream>
#include <raylib.h>
#include "ship.h"
#include "bullet.h"

int main() {
	const int screenW = 1350;
	const int screenH = 1050;

	InitWindow(screenW, screenH, "Asteroids");
	SetTargetFPS(60);

	Ship ship;
	ship.pos = { screenW / 2.0f, screenH / 2.0f };
	ship.rotation = 0.0f;

	std::vector<Bullet> bullets;
	//float fireCooldown = 0.10f;
	//float fireTimer = 0.0f;

	while(!WindowShouldClose()) {

		float dt = GetFrameTime();
		ship.Update(dt, screenW, screenH);


		if (IsKeyDown(KEY_SPACE) and ship.canShoot()) {
			Bullet b;
			b.Fire(ship.pos, ship.rotation);
			bullets.push_back(b);
			//fireTimer = fireCooldown;
		}

		for (auto& b : bullets) b.Update(dt, screenW, screenH);
		

		BeginDrawing();

			ClearBackground(BLACK);
			ship.Draw();
			for (auto& b : bullets) b.Draw();

		EndDrawing();
	}

	CloseWindow();

}