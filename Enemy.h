#pragma once
#include "Entity.h"
class Enemy : public Entity
{
public:
	~Enemy() {};

	std::vector<Entity::entityData> enemyData;

	bool Update(float deltaTime, Entity::entityData& data) override;
	virtual void Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E) = 0;
	void spawnEnemy(int x, int y, int width, int height, float speed, int life, int damage, int type);
	virtual Entity::entityData shoot(Entity::entityData data_E) = 0;

	int enemy_cd_per_type[5] = {1000};

};

