#pragma once
#include "raylib.h"
#include <vector>

struct Ship {
	float rotation;
	Vector2 pos;

	void Draw() const;

private:
	// Return the vertices of the ship in world coordinates or local ?
	std::vector<Vector2> getVertices const;
};