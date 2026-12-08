#include "Enemy.h"

void Enemy::Update(float deltaTime, Entity::entityData& data)
{
	if (!isAlive(data))
	{
		bool enemyDead = true;  //if true destroy enemy[i] and remove from vector
	}
}

void Enemy::Attack(float deltaTime, Entity::entityData data_E, Entity::entityData data_target)
{
}

void Enemy::spawnEnemy(int x, int y, int width, int height, float speed, int life, int damage, int type)
{
	Entity::entityData newEnemy{
		x, y, width, height, speed, life, damage, type
	};
	enemyData.push_back(newEnemy);
}

