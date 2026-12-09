#pragma once
#include "Entity.h"
class Enemy : public Entity
{
public:
	Enemy(Entity::entityData data) : Entity(data) {};
	~Enemy() {};

	std::vector<Entity::entityData> enemyData;

	bool Update(float deltaTime, Entity::entityData& data) override;
	virtual void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) = 0;
	Entity::entityData spawnEnemy(int x, int y, int width, int height, float speed, int life, int damage, int type);
	virtual Entity::entityData shoot(Entity::entityData data_E) = 0;
	void collisionDetection(entityData& data, entityData& data_target) override {};

	int enemy_cd_per_type[5] = {1000};

	Entity::entityData data_E;

};

