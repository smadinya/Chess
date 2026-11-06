#pragma once
#include "raylib.h"
#include <vector>

struct Ship {
	float rotation;
	Vector2 vel = {0.0f, 0.0f};
	Vector2 pos;

	void Update(float dt, float screenW, float screenH);
	void Draw() const;
	bool canShoot();

private:
	static constexpr float ROTATION_SPEED = 200.0f;
	static constexpr float THRUST_FORCE = 550.0f;
	static constexpr float DRAG = 0.98f;
	static constexpr float SHOOT_COOLDOWN = 0.1f;

	float shootTimer = 0.0f;

	// Return the vertices of the ship in world coordinates or local ?
	std::vector<Vector2> GetVertices() const;

};