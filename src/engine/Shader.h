#pragma once
#include <glad/glad.h>
class Shader {
public: Shader(const char* vertexKaynak, const char* fragmentKaynak);
	  ~Shader();
	  Shader(const Shader&) = delete;
	  Shader& operator=(const Shader&) = delete;
	  void use() const;
		 
	  

private:
	GLuint derle(GLenum tur, const char* kaynak);

	
	GLuint m_program = 0;
	
};