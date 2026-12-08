#pragma once
#include "Entity.h"
#include <cmath>
#include <algorithm>

class Player : public Entity
{
public:
	Player() {};
	~Player() {};
	void Update(float deltaTime) override;
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_P) override;
	void Attack(float deltaTime, Entity::entityData data_P) override;
	Entity::entityData initializePlayer(int x, int y, int width, int height, float speed, int life, int damage);
};

