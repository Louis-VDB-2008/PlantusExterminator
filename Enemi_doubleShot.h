#pragma once
#include "Enemy.h"
class Enemi_doubleShot : public Enemy
{
public:
	Enemi_doubleShot(Entity::entityData data) : data_E(data) {};
	~Enemi_doubleShot() {};

	//function
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) override;
	Entity::entityData shoot(Entity::entityData data_E) override;
	Entity::entityData second_shoot(Entity::entityData data_E);        //specific to this enemy type, shoot a second bullet at the bottom of the enemy
	bool Update(Entity::entityData& data) override;

	Entity::entityData data_E;
	bool enemyDead = false;
	int timer_move = 210;
};

