#include "engine/Shader.h"
#include <iostream>
GLuint Shader::derle(GLenum tur, const char* kaynak) {
	GLuint shader = glCreateShader(tur);
	glShaderSource(shader, 1, &kaynak, nullptr);
	glCompileShader(shader);

	GLint basarili = 0;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &basarili);
	if (!basarili)
	{
		char hata[512];
		glGetShaderInfoLog(shader, 512, nullptr, hata);
		std::cout << "Shader derleme hatasi: " << hata << "\n";
	}
	return shader;
}

Shader::Shader(const char* vertexKaynak, const char* fragmentKaynak) {
	GLuint vs = derle(GL_VERTEX_SHADER, vertexKaynak);
	GLuint fs = derle(GL_FRAGMENT_SHADER, fragmentKaynak);

	m_program = glCreateProgram();
	glAttachShader(m_program, vs);
	glAttachShader(m_program, fs);
	glLinkProgram(m_program);

	GLint basarili = 0;
	glGetProgramiv(m_program, GL_LINK_STATUS, &basarili);
	if (!basarili)
	{
		char hata[512];
		glGetProgramInfoLog(m_program, 512, nullptr, hata);
		std::cout << "Program baglama hatasi: " << hata << "\n";
	}
	glDeleteShader(vs);
	glDeleteShader(fs);
}

	Shader::~Shader() {
		glDeleteProgram(m_program);
	}
	void Shader::use() const
	{
		glUseProgram(m_program);
	}
	void Shader::setVec2(const char* isim, const Vec2& deger) const
	{
		GLint yer = glGetUniformLocation(m_program, isim);
		glProgramUniform2f(m_program, yer, deger.x, deger.y);
	}
	
	void Shader::setFloat(const char* isim, float deger) const {
		GLint yer = glGetUniformLocation(m_program, isim);
		glProgramUniform1f(m_program, yer, deger);
	}