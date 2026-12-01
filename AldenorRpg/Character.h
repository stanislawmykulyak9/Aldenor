#pragma once

#include "Entity.h"

class Character : public Entity {
public:
	virtual ~Character() = default;

protected:
	float speed = 200.0f;
};