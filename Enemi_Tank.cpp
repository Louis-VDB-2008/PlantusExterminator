#include "Enemi_Tank.h"

void Enemi_Tank::Move(float deltaTime, const int dx, const int dy, Entity::entityData& data_E)
{
	if (timer_move == 200) {
		timer_move = 0;
	}
	if (timer_move < 100) {
		data_E.position_y += data_E.speed * deltaTime;
		timer_move += 1;
	}
	else if (timer_move < 200) {
		data_E.position_y -= data_E.speed * deltaTime;
		timer_move += 1;
	}
}

Entity::entityData Enemi_Tank::shoot(Entity::entityData data_E)
{
	Entity::entityData bulletData{
		data_E.position_x + data_E.width / 2, // x position of the bullet (centered on the enemy)
		data_E.position_y + rand()% static_cast<int>(data_E.height) /2, // random number between top and bottom of enemi
		5,
		10,
		400.0f,
		1,
		data_E.damage, // damage of the bullet (same as enemy)
		1  //type = 1 for enemy bullet
	};
	return bulletData;
}

bool Enemi_Tank::Update(Entity::entityData& data)
{
	if (!isAlive(data))
	{
		enemyDead = true;  //if true destroy enemy[i] and remove from vector
		return false;
	}
	return true;
}

void Enemi_Tank::get_hit()
{
	Enemi_Tank::Update(data_E);
	if (enemyDead == false) {
		//play animation
	}
}
