#include "Bullet.h"

bool Bullet::Update(float deltaTime, Entity::entityData& data)
{
	if(data.position_x < 0 || data.position_x > 800 || data.position_y < 0 || data.position_y > 600)
	{
		isAlive = false;
		return true;
	}
	return false;
}

void Bullet::Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_B)
{
		data_B.position_x += data_B.speed * deltaTime;
}

void Bullet::collisionDetection(Entity::entityData& data, Entity::entityData& data_target)
{
	if (data.position_x < data_target.position_x + data_target.width &&
		data.position_x + data.width > data_target.position_x &&
		data.position_y < data_target.position_y + data_target.height &&
		data.position_y + data.height > data_target.position_y)
	{
		if (data.type != data_target.type)
		{
			Entity::set_damage(data_target, data.damage);
			isAlive = false;
		}
	}
}
