#pragma once
#include "Enemy.h"
class Enemi_fastShot : public Enemy
{
public:
	Enemi_fastShot(Entity::entityData data) : Enemy(data) {};
	~Enemi_fastShot() {};
	void Move(float deltaTime, const int dx, const int dy, Entity::entityData& data_E) override;
	Entity::entityData shoot(Entity::entityData data_E) override;
	bool Update(Entity::entityData& data) override;
	Entity::entityData second_shoot(Entity::entityData data_E) override;

	int timer_move = 70;
};

