#pragma once
#include "Enemy.h"
class Enemi_Tank : public Enemy
{
	//this enemy is moving slower than other, his timer between shot is also hudge, he has a lot of pv

	Enemi_Tank(Entity::entityData data) : data_E(data){}
	~Enemi_Tank(){}

	//function
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) override;
	Entity::entityData shoot(Entity::entityData data_E) override;
	bool Update(Entity::entityData& data) override;
	void get_hit();    //exlusive at Tank, animation when hit

	Entity::entityData data_E;
	bool enemyDead = false;
	int timer_move = 100; //less than other
};

