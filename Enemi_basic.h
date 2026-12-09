#pragma once
#include "Enemy.h"
class Enemi_basic : public Enemy
{
public:
	Enemi_basic() {};
	~Enemi_basic() {};
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) override;
	Entity::entityData shoot(Entity::entityData data_E) override;

	int timer_move = 250;
	int damage = 1;
	int life = 1;
	int width = 50;
	int height = 50;
};

