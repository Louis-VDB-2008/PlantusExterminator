#include "Enemy.h"

void Enemy::Move(float deltaTime, const float dx, float dy, entityData& data_E)
{
	dy = 0.0f; // Enemy only moves horizontally
	data_E.position_x += dx * data_E.speed * deltaTime;
}
