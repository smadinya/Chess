#include "Bullet.h"
#include "raymath.h"
#include <cmath>


void Bullet::Fire(Vector2 origin, float rot) {
	// create a bullet at the origin point, with velocity
	// need radians, put bullet at origin, give it velocity, in the correct direction
	// set the lifetime, set it to active, 

	float rad = rot * DEG2RAD;
	pos = origin;
	vel = { std::sin(rad) * SPEED, -std::cos(rad) * SPEED };
	lifetime = MAX_LIFE;
	active = true;
}

void Bullet::Update(float dt, float screenW, float screenH) {
	// If the bullet is inactive, end this function. If bullet has no more lifetime, set to not active
	// Decrease the lifetime of the bullet based on dt
	// Increase the position based on velocity, wrap the screen,
	if (!active) return;
	lifetime -= dt;
	if (lifetime <= 0.0f) {
		active = false;
		return;
	}

	pos.x += vel.x * dt;
	pos.y += vel.y * dt;

}

void Bullet::Draw() const {
	if (!active) return;

	DrawCircleV(pos, 1.0f, WHITE);
}