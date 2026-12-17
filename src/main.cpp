
#include "engine/Color.h"
#include <glad/glad.h>
#include "engine/Sdl.h"
#include "engine/Window.h"
#include <iostream>

extern "C"
{
	__declspec(dllexport) unsigned long NvOptimusEnablement = 0x00000001;
	__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
	
int main()
{

	Sdl sdl;
	if (!sdl.ok())
	{
		return 1;
	}

	Window window("game-and-engine", 1280, 720);
	if (!window.isOpen())
	{
		return 1;
	}

	Color clearColor{ 0.10f, 0.12f, 0.18f, 1.0f };

	float koseler[] = {
		-0.5f, -0.5f,
		0.5f, -0.5f,
		0.0f, 0.5f
	};

	GLuint vbo = 0;
	glCreateBuffers(1, &vbo);
	glNamedBufferData(vbo, sizeof(koseler), koseler, GL_STATIC_DRAW);

	GLuint vao = 0;
	glCreateVertexArrays(1, &vao);
	glVertexArrayVertexBuffer(vao, 0, vbo, 0, 2 * sizeof(float));
	glEnableVertexArrayAttrib(vao, 0);
	glVertexArrayAttribFormat(vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(vao, 0, 0);

	const char* vertexKaynak = R"(
		#version 460 core
		layout(location = 0) in vec2 aPos;	
		void main()
{
	gl_Position = vec4(aPos, 0.0, 1.0);
}
	)";

	const char* fragmentKaynak = R"(
#version 460 core
out vec4 FragColor;

void main()
{
	FragColor = vec4(1.0, 0.5, 0.2, 1.0);
}
			)";

	GLuint vs = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vs, 1, &vertexKaynak, nullptr);
	glCompileShader(vs);

	GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fs, 1, &fragmentKaynak, nullptr);
	glCompileShader(fs);

	GLuint program = glCreateProgram();
	glAttachShader(program, vs);
	glAttachShader(program, fs);
	glLinkProgram(program);



	GLint basarili = 0;
	glGetShaderiv(vs, GL_COMPILE_STATUS, &basarili);
	if (!basarili)
	{
		char hata[512];
		glGetShaderInfoLog(vs, 512, nullptr, hata);
		std::cout << "Vertex shader hatasi: " << hata << "\n";
	}
	basarili = 0;
	glGetShaderiv(fs, GL_COMPILE_STATUS, &basarili);
	if (!basarili) {
		char hata[512];
		glGetShaderInfoLog(fs, 512, nullptr, hata);
		std::cout << "Fragment shader hatasi: " << hata << "\n";
	}

	basarili = 0;
	glGetProgramiv(program, GL_LINK_STATUS, &basarili);
	if (!basarili) {
		char hata[512];
		glGetProgramInfoLog(program, 512, nullptr, hata);
		std::cout << "Program shader hatasi: " << hata << "\n";

	}

	glDeleteShader(vs);
	glDeleteShader(fs);
		 
	
	while (window.isOpen())
	{
		window.pollEvents();
		glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
		glClear(GL_COLOR_BUFFER_BIT);
		glUseProgram(program);
		glBindVertexArray(vao);
		glDrawArrays(GL_TRIANGLES, 0, 3);
		window.swapBuffers();
		
	}

	glDeleteVertexArrays(1, &vao);
	glDeleteBuffers(1, &vbo);
	glDeleteProgram(program);

	return 0;
}

