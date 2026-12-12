#include <iostream>
#include <cmath>

struct Vec2 {
	float x = 0.0f;
	float y = 0.0f;
};

Vec2 operator+(Vec2 a, Vec2 b)
{
	return Vec2{ a.x + b.x, a.y + b.y };
}

Vec2 operator*(Vec2 v, float s) {
	return Vec2{ v.x * s, v.y * s };
}
Vec2 operator*(float s, Vec2 v) {
	return v * s;
}

float length(Vec2 v) {
	return std::sqrt(v.x * v.x + v.y * v.y);
}

Vec2 operator-(Vec2 a, Vec2 b) {
	return Vec2{ a.x - b.x , a.y - b.y };
}

float dot(Vec2 a, Vec2 b) {
	return a.x * b.x + a.y * b.y;
}

Vec2 normalize(Vec2 v) {
	float len = length(v);
	if (len == 0.0f) {
		return Vec2{};
	}
	return Vec2{ v.x / len, v.y / len };
}

int main()
{
	Vec2 position{ 3.0f, 0.0f };
	Vec2 velocity{ 1.5f, -2.0f };
	position = position + velocity;
		std::cout << "Pos: " << position.x << ", " << position.y << "\n";

		Vec2 v{ 3.0f, 4.0f };
	std::cout << "Length: " << length(v) << "\n";

	Vec2 a{ 5.0f, 5.0f };
	Vec2 b{ 2.0f, 1.0f };
	Vec2 diff = a - b;
	std::cout << "Diff: " << diff.x << ", " << diff.y << "\n";
	std::cout << "Distance: " << length(diff) << "\n";

	Vec2 n = normalize(v);
	std::cout << "Normalized: " << n.x << ", " << n.y << "\n";

	std::cout << "Dot: " << dot(Vec2{ 1.0f, 0.0f }, Vec2{ 0.0f, 1.0f }) << "\n";
	return 0;
}