#include "Enemy.h"

Entity::entityData Enemy::spawnEnemy(float x, float y, float width, float height, float speed, float life, float damage, float type)
{
	Entity::entityData newEnemy{
		x, y, width, height, speed, life, damage, type
	};
	return newEnemy;
}

float score(Entity::entityData data) {
	float score = 0;
	bool enemyDead = true;
	if (enemyDead == true) {
		enemyDead = false;
		score += 5 * data.type;
	}
	return score;

}

