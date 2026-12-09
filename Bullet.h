#pragma once
#include "Entity.h"
class Bullet: public Entity
{
public:
	Bullet(Entity::entityData data): data_B(data) {};
	~Bullet() {};

	void Update(float deltaTime, Entity::entityData& data) override;
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_B) override;
	void collisionDetection(Entity::entityData& data, Entity::entityData& data_target) override {};
private:
	Entity::entityData data_B;
};

