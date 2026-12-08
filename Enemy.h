#pragma once
#include "Entity.h"
class Enemy : public Entity
{
	void Update(float deltaTime) override;
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) override;
	void Attack(float deltaTime, Entity::entityData data_E, Entity::entityData data_target) override;
};

