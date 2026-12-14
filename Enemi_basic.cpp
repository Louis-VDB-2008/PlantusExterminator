#include "Enemi_basic.h"

Entity::entityData Enemi_basic::shoot(Entity::entityData data_E)
{
	Entity::entityData bulletData{
		data_E.position_x + data_E.width / 2, // x position of the bullet (centered on the enemy)
		data_E.position_y, // top of the enemy
		5,
		10,
		500.0f, // speed of the bullet
		1, //not used
		data_E.damage, // damage of the bullet (same as enemy)
		1  //type = 1 for enemy bullet
	};
	return bulletData;
}

bool Enemi_basic::Update(Entity::entityData& data)
{
		if (!isAlive(data))
		{
			enemyDead = true;  //if true destroy enemy[i] and remove from vector
			return false;
		}
		return true;

}

Entity::entityData Enemi_basic::second_shoot(Entity::entityData data_E)
{
	return Entity::entityData();
}

	void Enemi_basic::Move(float deltaTime, const float dx, const float dy, Entity::entityData & data_E)
	{
		if (timer_move == 240) {
			timer_move = 0;
		}
		if (timer_move < 120) {
			data_E.position_y -= data_E.speed * deltaTime;
			timer_move	 += 1;
		}
		else if (timer_move < 240) {
			data_E.position_y += data_E.speed * deltaTime;
			timer_move += 1;
		}
	}