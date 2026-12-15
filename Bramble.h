#pragma once
#include "Entity.h"
class Bramble : public Entity
{
public:

	Bramble() {};
	~Bramble() {};

	bool Update(Entity::entityData& data) override;
	void Move(float deltaTime, const int dx, const int dy, Entity::entityData& data) override;
	void collisionDetection(Entity::entityData& data, Entity::entityData& data_target) override;
	Entity::entityData init_bramble(int y);

	int timer_life = 200;
};