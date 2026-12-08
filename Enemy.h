#pragma once
#include "Entity.h"
class Enemy : public Entity
{
public:
	~Enemy() {};

	std::vector<Entity::entityData> enemyData;

	void Update(float deltaTime, Entity::entityData& data) override;
	virtual void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) = 0;
	virtual void Attack(float deltaTime, Entity::entityData data_E, Entity::entityData data_target) override = 0;
	void spawnEnemy(int x, int y, int width, int height, float speed, int life, int damage, int type);
	virtual Entity::entityData shoot(float deltaTime, Entity::entityData data_E) = 0;
};

