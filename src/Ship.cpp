#include "Ship.h"

std::vector<Vector2> Ship::getVertices() const {
	std::vector<Vector2> vertices(3);
	float cosShip = cosf(rotation
}

void Ship::Draw() const {
	auto verts = Ship::getVertices();

}