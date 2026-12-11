#include <iostream>

struct Vec2
{
	float x = 0.0f;
	float y = 0.0f;
};

int main()
{
	Vec2 position;
	position.x = 3.0f;
	Vec2 velocity{ 1.5f, -2.0f };

	position.x = position.x + velocity.x;
	position.y = position.y + velocity.y;

	std::cout << "Pos: " << position.x << ", " << position.y << "\n";
	return 0;
}