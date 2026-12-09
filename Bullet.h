#pragma once
#include "Entity.h"
class Bullet: public Entity
{
public:
	Bullet(Entity::entityData data){};
	~Bullet() {};

	void Update(float deltaTime, Entity::entityData& data) override;
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_B) override;
};

