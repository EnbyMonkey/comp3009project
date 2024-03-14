#pragma once
#include "defs.h"
#include "Model.h"

class Cube : public Model {
public:
	Cube();
	~Cube();

	Cube(std::map<std::string, unsigned int> attribs);

	void render();
};
