#include "engine/Vec2.h"
#include <cmath>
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