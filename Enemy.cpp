#include "Enemy.h"

void Enemy::Update(float deltaTime, Entity::entityData& data)
{
	if (!isAlive(data))
	{
		bool enemyDead = true;  //if true destru enemi[i] and remove from vector
	}
}

void Enemy::Attack(float deltaTime, Entity::entityData data_E, Entity::entityData data_target)
{
}

void Enemy::spawnEnemy(int x, int y, int width, int height, float speed, int life, int damage)
{
	Entity::entityData newEnemy{
		x, y, width, height, speed, life, damage, 1 // type = 1 for enemy
	};
	enemyData.push_back(newEnemy);
}

