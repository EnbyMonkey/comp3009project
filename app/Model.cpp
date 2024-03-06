#include "Model.h"

Model::Model(std::string vertexShaderFilePath,
	std::string fragmentShaderFilePath, 
	std::vector<glm::vec3> vertices, 
	std::vector<glm::vec2> uvs,
	std::vector<glm::vec3> normals,
	std::vector<unsigned short> indices,
	std::vector<glm::vec3> indexed_vertices,
	std::vector<glm::vec2> indexed_uvs,
	std::vector<glm::vec3> indexed_normals) :
shader(vertexShaderFilePath, fragmentShaderFilePath),
vertices(vertices),
uvs(uvs),
normals(normals),
indices(indices),
indexed_vertices(indexed_vertices),
indexed_uvs(indexed_uvs),
indexed_normals(indexed_normals)
{}

Model::~Model() {};

void Model::render(glm::mat4 MVP) {}

void Model::initGeom() {}

void Model::initGeom(std::string vertex_shader, std::string fragment_shader) {
	
}

