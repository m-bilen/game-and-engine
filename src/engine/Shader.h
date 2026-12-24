#pragma once
#include <glad/glad.h>
#include "engine/Vec2.h"
class Shader {
public: Shader(const char* vertexKaynak, const char* fragmentKaynak);
	  ~Shader();
	  Shader(const Shader&) = delete;
	  Shader& operator=(const Shader&) = delete;
	  void use() const;
	  void setVec2(const char* isim, const Vec2& deger) const;
	  void setFloat(const char* isim, float deger) const;
		 
	  

private:
	GLuint derle(GLenum tur, const char* kaynak);

	
	GLuint m_program = 0;
	
};