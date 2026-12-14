#pragma once
#include "Entity.h"
class Enemy : public Entity
{
public:
	Enemy() {};
	Enemy(const Entity::entityData& data) : data_E(data) {}
	virtual ~Enemy() = default;

	std::vector<Entity::entityData> enemyData;

	virtual void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) = 0;
	Entity::entityData spawnEnemy(int x, int y, int width, int height, float speed, int life, int damage, int type);
	virtual Entity::entityData shoot(Entity::entityData data_E) = 0;
	void collisionDetection(entityData& data, entityData& data_target) override {};
	virtual Entity::entityData second_shoot(Entity::entityData data_E) = 0;

	int cd_attak = 2;

	Entity::entityData data_E;
	bool enemyDead = false;
};

