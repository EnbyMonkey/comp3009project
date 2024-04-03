#pragma once
#include "Model.h"
#include "defs.h"

class Plane : public Model {
public:
	Plane();
	~Plane();

	Plane(std::map<std::string, unsigned int> attribs);

	void render();
};

