#pragma once
#include "Model.h"
#include "defs.h"

class Plane : public Model {
public:
	Plane();
	~Plane();

	void render();
};

