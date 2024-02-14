#include "Model.h"

Model::Model() {}

Model::Model(Vertices v, Indices i) {
	vertices = v;
	indices = i;
}

Model::~Model() {};

