#include "Cube.h"

Cube::Cube() {}
Cube::~Cube() {}

Cube::Cube(std::map<std::string, GLuint> attribs) {
	unsigned int vertexPositionLocation = attribs["vtxPos"];
	unsigned int vertexColourLocation = attribs["vtxColour"];
	//unsigned int vertexNormalLocation = attribLocations["normal"];

	// add initGeom code here
}

void Cube::render() {
	glBindVertexArray(cubeVAO); // VAO or whatever it's called in Model
	glDrawArrays(GL_TRIANGLES, 0, 36);
	glBindVertexArray(0);
}