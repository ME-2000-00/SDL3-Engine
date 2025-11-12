#pragma once
#include "shader.h"

#include <glm.hpp>
#include <gtc/matrix_transform.hpp>
#include <glad/glad.h> // or <GL/gl3w.h>, depending on your setup

class Mesh {
public:
	Mesh();
	~Mesh();

	void define_program(const std::string& vert_path, const std::string& frag_path);
	void define_VBO();
	// dont use before  "define_VBO();"
	void define_VAO();

	void render();
	void update(float& dt);

	void cleanup();


private:
	unsigned int VBO, VAO, PROGRAM;
	int vertexCount;
};