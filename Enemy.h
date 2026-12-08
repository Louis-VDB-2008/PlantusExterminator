#pragma once
#include "Entity.h"
class Enemy : public Entity
{
public:

	std::vector<Entity::entityData> enemyData;

	void Update(float deltaTime, Entity::entityData& data) override;
	void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) override;
	void Attack(float deltaTime, Entity::entityData data_E, Entity::entityData data_target) override;
	void spawnEnemy(int x, int y, int width, int height, float speed, int life, int damage);
};

