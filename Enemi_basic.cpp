#include "Enemi_basic.h"

Entity::entityData Enemi_basic::shoot(float deltaTime, Entity::entityData data_E)
{
	Entity::entityData bulletData{
		data_E.position_x + data_E.width / 2, // x position of the bullet (centered on the enemy)
		data_E.position_y, // top of the enemy
		5,
		10,
		500.0f, // speed of the bullet
		1, //not used
		data_E.damage, // damage of the bullet (same as enemy)
		1 // type of the bullet (1 = enemy)
	};
	return bulletData;
}

	void Enemi_basic::Move(float deltaTime, const float dx, const float dy, Entity::entityData & data_E)
	{
		if (timer == 500) {
			timer = 0;
		}
		if (timer < 250) {
			data_E.position_y += data_E.speed * deltaTime;
			timer += 1;
		}
		else if (timer < 500) {
			data_E.position_y -= data_E.speed * deltaTime;
			timer += 1;
		}
	}
