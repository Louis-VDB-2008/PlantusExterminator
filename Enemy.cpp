#include "Enemy.h"

bool Enemy::Update(float deltaTime, Entity::entityData& data)
{
	if (!isAlive(data))
	{
		bool enemyDead = true;  //if true destroy enemy[i] and remove from vector
		return false;
	}
	return true;
}

void Enemy::spawnEnemy(int x, int y, int width, int height, float speed, int life, int damage, int type)
{
	Entity::entityData newEnemy{
		x, y, width, height, speed, life, damage, type
	};
	enemyData.push_back(newEnemy);
}

int score(Entity::entityData data) {
	int score = 0;
	bool enemyDead = true;
	if (enemyDead == true) {
		enemyDead = false;
		score += 5 * data.type;
	}
	return score;

}

