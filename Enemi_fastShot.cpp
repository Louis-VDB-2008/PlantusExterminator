#include "Enemi_fastShot.h"

void Enemi_fastShot::Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E)
{
	if (timer_move == 180) {
		timer_move = 0;
	}
	if (timer_move < 90) {
		data_E.position_y += data_E.speed * deltaTime;
		timer_move += 1;
	}
	else if (timer_move < 180) {
		data_E.position_y -= data_E.speed * deltaTime;
		timer_move += 1;
	}
}

Entity::entityData Enemi_fastShot::shoot(Entity::entityData data_E)
{
	Entity::entityData bulletData{
		data_E.position_x + data_E.width / 2, // x position of the bullet (centered on the enemy)
		data_E.position_y, // top of the enemy
		5,
		10,
		700.0f,  //more speed than usual
		1,
		data_E.damage, // damage of the bullet (same as enemy)
		1  //type = 1 for enemy bullet
	};
	return bulletData;
}

bool Enemi_fastShot::Update(Entity::entityData& data)
{
	if (!isAlive(data))
	{
		enemyDead = true;
		return false;
	}
	return true;
}

Entity::entityData Enemi_fastShot::second_shoot(Entity::entityData data_E)
{
	return Entity::entityData();
}
