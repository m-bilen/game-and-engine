#pragma once
#include <glad/glad.h>
#include <vector>

class Mesh {
public:
	Mesh(const std::vector<float>& koseler);
	~Mesh();
	Mesh(const Mesh&) = delete;
	Mesh& operator=(const Mesh&) = delete;
	void draw() const;
private:
	GLuint m_vao = 0;
	GLuint m_vbo = 0;
	int m_koseSayisi = 0;
};