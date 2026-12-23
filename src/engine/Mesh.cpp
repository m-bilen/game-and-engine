#include "engine/Mesh.h"
Mesh::Mesh(const std::vector<float>& koseler)
{
	m_koseSayisi = (int)(koseler.size() / 2);

	glCreateBuffers(1, &m_vbo);
	glNamedBufferData(m_vbo, koseler.size() * sizeof(float), koseler.data(), GL_STATIC_DRAW);

	glCreateVertexArrays(1, &m_vao);
	glVertexArrayVertexBuffer(m_vao, 0, m_vbo, 0, 2 * sizeof(float));
	glEnableVertexArrayAttrib(m_vao, 0);
	glVertexArrayAttribFormat(m_vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(m_vao, 0, 0);
}
Mesh::~Mesh() {
	glDeleteVertexArrays(1, &m_vao);
	glDeleteBuffers(1, &m_vbo);
}

	void Mesh::draw() const {
		glBindVertexArray(m_vao);
		glDrawArrays(GL_TRIANGLES, 0, m_koseSayisi);
	}


