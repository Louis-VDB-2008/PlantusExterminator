#pragma once
#include "Entity.h"
#include <cmath>
#include <algorithm>

class Player : public Entity
{
public:
	Player();
	~Player();
	void Update(float deltaTime) override;
	void Move(float deltaTime, const float dx, const float dy, entityData data_P) override;
	void Attack(float deltaTime, entityData data_P) override;
	entityData initializePlayer(int x, int y, int width, int height, float speed, int life, int damage);
};

