#pragma once
#include "Enemy.h"
class Enemi_basic : public Enemy
{
public:
	Enemi_basic() {};
	~Enemi_basic() {};
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) override;
	void Attack(float deltaTime, Entity::entityData data_E, Entity::entityData data_target) override;
	Entity::entityData shoot(float deltaTime, Entity::entityData data_E) override;

	int timer = 250;
};

