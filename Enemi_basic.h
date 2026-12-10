#pragma once
#include "Enemy.h"
class Enemi_basic : public Enemy
{
public:
	Enemi_basic(Entity::entityData data) : data_E(data) {};
	~Enemi_basic() {};
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) override;
	std::vector<int> get_value();
	Entity::entityData shoot(Entity::entityData data_E) override;
	bool Update(float deltaTime, Entity::entityData& data) override;

	Entity::entityData data_E;

	bool enemyDead = false;
	int timer_move = 250;
};

