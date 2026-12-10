#include "Enemy.h"

Entity::entityData Enemy::spawnEnemy(int x, int y, int width, int height, float speed, int life, int damage, int type)
{
	Entity::entityData newEnemy{
		x, y, width, height, speed, life, damage, type
	};
	return newEnemy;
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

