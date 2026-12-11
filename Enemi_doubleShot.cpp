#include "Enemi_doubleShot.h"

void Enemi_doubleShot::Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_E)  //mouvement de haut en bas
{
	if (timer_move == 500) {
		timer_move = 0;
	}
	if (timer_move < 250) {
		data_E.position_y += data_E.speed * deltaTime;
		timer_move += 1;
	}
	else if (timer_move < 500) {
		data_E.position_y -= data_E.speed * deltaTime;
		timer_move += 1;
	}
}

Entity::entityData Enemi_doubleShot::shoot(Entity::entityData data_E)
{
	Entity::entityData bulletData{
		data_E.position_x + data_E.width / 2, // x position of the bullet (centered on the enemy)
		data_E.position_y, // top of the enemy
		5,
		10,
		500.0f,
		1,
		data_E.damage, // damage of the bullet (same as enemy)
		1  //type = 1 for enemy bullet
	};
	return bulletData;
}

Entity::entityData Enemi_doubleShot::second_shoot(Entity::entityData data_E)
{
	Entity::entityData bulletData{
		data_E.position_x + data_E.width / 2,  // x position of the bullet (centered on the enemy)
		data_E.position_y - data_E.height,    //bottom of the enemy
		5,
		10,
		500.0f,
		1,
		data_E.damage, // damage of the bullet (same as enemy)
		1  //type = 1 for enemy bullet
	};
	return bulletData;
}

bool Enemi_doubleShot::Update(Entity::entityData& data)    //check if enemy is alive
{
	if (!isAlive(data))
	{
		enemyDead = true;
		return false;
	}
	return true;
}
