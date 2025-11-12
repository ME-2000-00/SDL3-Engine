


#include "Mesh.h"


Mesh::Mesh()
{
	define_VBO();
	define_program("shaders/default.vert", "shaders/default.frag");
}

Mesh::~Mesh()
{

}

void Mesh::define_program(const std::string& vert_path, const std::string& frag_path) {
	PROGRAM = CreateShader(vert_path, frag_path);
}

void Mesh::define_VBO() {


}

void Mesh::define_VAO() {


}



void Mesh::render()
{
	glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}

void Mesh::update(float& dt)
{

}

void Mesh::cleanup()
{

}

