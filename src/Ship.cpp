#include "Ship.h"
#include "raymath.h"
#include <cmath>

///////////////////////////////////////
// Rotation wrapping helper function //
///////////////////////////////////////
float WrapAngle(float angle) {
	double remainder = std::fmod(angle, 360.0);
	return remainder < 0 ? remainder + 360.0 : remainder;
}

std::vector<Vector2> Ship::GetVertices() const {
	float rad = rotation * DEG2RAD;
	float sinR = std::sin(rad);
	float cosR = std::cos(rad);

	// local space: nase=(0, -12), left=(-8,8), right=(8,8)
	auto transform = [&](float lx, float ly) -> Vector2 {
		return {
			pos.x + lx * cosR - ly * sinR,
			pos.y + lx * sinR + ly * cosR
		};
	};

	return {
		transform(0.0f, -12.0f),
		transform(-8.0f, 8.0f),
		transform(8.0f, 8.0f)
	};
}

void Ship::Draw() const {
	auto verts = GetVertices();
	DrawLineV(verts[0], verts[1], WHITE);
	DrawLineV(verts[1], verts[2], WHITE);
	DrawLineV(verts[2], verts[0], WHITE);
	DrawText(TextFormat("rot:%.1f vx:%.1f vy:%.1f", rotation, vel.x, vel.y), 10, 10, 18, GREEN);
	DrawText(TextFormat("xpos:%.1f ypos:%.1f", pos.x, pos.y), 10, 30, 18, GREEN);
}

void Ship::Update(float dt, float screenW, float screenH) {
	// -- Lower Timer -----------------------
	shootTimer = std::max(0.0f, shootTimer - dt);

	// -- Rotation --------------------------
	if (IsKeyDown(KEY_LEFT)) rotation -= ROTATION_SPEED * dt;
	if (IsKeyDown(KEY_RIGHT)) rotation += ROTATION_SPEED * dt;
	// Keep rotation value between 0-360
	rotation = WrapAngle(rotation);


	// -- Thrust -----------------------------
	if (IsKeyDown(KEY_UP)) {
		float rad = rotation * DEG2RAD;
		vel.x += std::sin(rad) * THRUST_FORCE * dt;
		vel.y -= std::cos(rad) * THRUST_FORCE * dt;
	}


	// -- Drag -------------------------------
	vel.x *= DRAG;
	vel.y *= DRAG;

	// -- Update Position -------------------
	pos.x += vel.x * dt;
	pos.y += vel.y * dt;

	// -- Screen Wrap --------------------------
	if (pos.x < 0.0f)		pos.x += screenW;
	if (pos.x > screenW)	pos.x -= screenW;
	if (pos.y < 0.0f)		pos.y += screenH;
	if (pos.y > screenH)	pos.y -= screenH;
}

bool Ship::canShoot() {
	// we run on a .25 second timer. 
	if (shootTimer > 0.0f) return false;
	shootTimer = SHOOT_COOLDOWN;
	return true;
}

