#include "Enemi_Tank.h"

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
