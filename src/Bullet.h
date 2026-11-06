#pragma once
#include "raylib.h"

struct Bullet {
	Vector2 vel;
	Vector2 pos;
	float lifetime;
	bool active;

private:
	static constexpr float SPEED = 600.0f;
	static constexpr float MAX_LIFE = 3.0f;

public:
	void Fire(Vector2 origin, float rot);
	void Update(float dt, float screenW, float screenH);
	void Draw() const;
};