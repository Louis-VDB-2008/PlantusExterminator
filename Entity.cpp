#include "Entity.h"

int Entity::getLife(entityData& data)
{
    return data.life;
}

bool Entity::isAlive(entityData& data)
{
	return getLife(data) > 0;
}

int Entity::getPosition(entityData& data)
{
	return data.position_x;
}

void Entity::setPosition(entityData& data, int x, int y)
{
	data.position_x = x;
	data.position_y = y;
}

int Entity::set_damage(entityData& data, int damage)
{
	data.life -= damage;
	return data.life;
}

int Entity::heal(entityData& data, int heal)
{
	data.life += heal;
	return data.life;
}
