#pragma once

#include "Entity.h"

class Zombie : public Entity {


public:
	void OnInitialize() override;
	void OnCollision(Entity* collidedWith) override;
	void OnUpdate() override;

private:
	int plife = 1;
};