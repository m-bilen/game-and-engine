#pragma once

struct Vec2 {
	float x = 0.0f;
	float y = 0.0f;
};

Vec2 operator+(Vec2 a, Vec2 b);
Vec2 operator-(Vec2 a, Vec2 b);
Vec2 operator*(Vec2 v, float s);
Vec2 operator*(float s, Vec2 v);
float length(Vec2 v);
float dot(Vec2 a, Vec2 b);
Vec2 normalize(Vec2 v);


