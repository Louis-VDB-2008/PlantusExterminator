#pragma once
#include "Entity.h"
class Enemy : public Entity
{
	void Update(float deltaTime) override;
	void Move(float deltaTime, const float dx, float dy, entityData data_E) override;
	void Attack(float deltaTime, entityData data_E) override;
};

