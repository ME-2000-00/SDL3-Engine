#version 330 core

layout(location = 0) in vec3 aPos;




void main() {
	// Vertex shader main function


	gl_Position = vec4(aPos, 1.0);
}