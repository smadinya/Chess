#include <iostream>
#include <raylib.h>

int main() {
	const int screenWidth = 1350;
	const int screenHeight = 1050;

	InitWindow(screenWidth, screenHeight, "Asteroids");

	Vector2 shipPos = { screenWidth / 2.0f, screenHeight / 2.0f };
	float shipAngle = 20.0f; // Ship's rotation angle in degrees
	

	Vector2 shipOffsets[3] = {
		{0.0f, 0.0f},
		{-20.0f, 40.0f},
		{20.0f, 40.0f}
	};

	SetTargetFPS(60);

	while(!WindowShouldClose()) {
		float dt = GetFrameTime();
		const float rotationSpeed = 90.0f; // Degrees per second
		Vector2 shipTris[3];
		Vector2 shipLine[2];
		float cosShip = cosf(shipAngle);
		float sinShip = sinf(shipAngle);


		
		if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
			shipAngle -= rotationSpeed * dt * DEG2RAD;
		}
		if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
			shipAngle += rotationSpeed * dt * DEG2RAD;
		}
		if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
			shipPos.x += 200.0f * sinShip * dt;
			shipPos.y -= 200.0f * cosShip * dt;
		}
		shipLine[0].x = shipPos.x + sinShip * 10.0f;
		shipLine[0].y = shipPos.y - cosShip * 10.0f;
		shipLine[1].x = shipPos.x + sinShip * 30.0f;
		shipLine[1].y = shipPos.y - cosShip * 30.0f;
		
		for (int i = 0; i < 3; i++) {
			Vector2 rot;
			rot.x = shipOffsets[i].x * cosShip - shipOffsets[i].y * sinShip;
			rot.y = shipOffsets[i].x * sinShip + shipOffsets[i].y * cosShip;
			shipTris[i].x = shipPos.x + rot.x;
			shipTris[i].y = shipPos.y + rot.y;
		}
		BeginDrawing();

		ClearBackground(BLACK);
		DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
		DrawTriangle(shipTris[0], shipTris[1], shipTris[2], RAYWHITE);
		DrawLineV(shipLine[0], shipLine[1], DARKGRAY);


		EndDrawing();
	}

	CloseWindow();

}