#pragma once
#include "Enemy.h"
class Enemi_basic : public Enemy
{
public:
	Enemi_basic(Entity::entityData data) : Enemy(data) {};
	~Enemi_basic() {};
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) override;
	std::vector<int> get_value();
	Entity::entityData shoot(Entity::entityData data_E) override;

	Entity::entityData data_Eb;

	int timer_move = 250;
};

