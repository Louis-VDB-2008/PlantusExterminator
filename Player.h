#pragma once
//#include "Entity.h"
#include "Bullet.h"
#include <algorithm>

class Player : public Entity
{
public:
	Player() {};
	~Player() {};
	bool isDead = false;
	bool Update(Entity::entityData& data) override;
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_P) override;
	void collisionDetection(Entity::entityData& data, Entity::entityData& data_target) override;
	void change_weapon(Entity::entityData& data);  //increase damage with a limit at 10

	// create a bullet from player
	Entity::entityData shoot(Entity::entityData data_P);


	//initialize player data
	Entity::entityData initializePlayer(int x, int y, int width, int height, float speed, int life, int damage);  
};

