#include "Entity.h"

float Entity::getLife(entityData& data)
{
    return data.life;
}

bool Entity::isAlive(entityData& data)
{
	return getLife(data) > 0;
}

float Entity::getPosition(entityData& data)
{
	return data.position_x;
}


void Entity::set_damage(entityData& data, float damage)
{
	data.life -= damage;
	if (data.life < 0) {
		data.life = 0;
	}
}

float Entity::heal(entityData& data, int heal)
{
	data.life += heal;
	return data.life;
}
