#include "Enemy.h"

void Enemy::Move(float deltaTime, const float dx, float dy, entityData& data_E)
{
	dy = 0.0f; // Enemy only moves horizontally
	data_E.position_x += dx * data_E.speed * deltaTime;
}

void Enemy::spawnEnemy(int x, int y, int width, int height, float speed, int life, int damage)
{
	Entity::entityData newEnemy{
		x, y, width, height, speed, life, damage, 1 // type = 1 for enemy
	};
	enemyData.push_back(newEnemy);
}
