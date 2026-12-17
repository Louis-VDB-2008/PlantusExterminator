#include "Bullet.h"

bool Bullet::Update(Entity::entityData& data)
{
	if(data.position_x < 0 || data.position_x > 800 || data.position_y < 0 || data.position_y > 600)
	{
		isAlive = false;
		return true;
	}
	return false;
}

void Bullet::Move(float deltaTime, const int dx, const int dy, Entity::entityData& data_B)
{
	if (data_B.type == 0) { // Player bullet
		data_B.position_x += data_B.speed * deltaTime;
	}
	if (data_B.type == 1) { // Enemy bullet
		data_B.position_x -= data_B.speed * deltaTime;
	}
}

void Bullet::collisionDetection(Entity::entityData& data, Entity::entityData& data_target)
{
	if (!isAlive || data_target.life <= 0)
	{
		return;
	}
	if (data.position_x < data_target.position_x + data_target.width &&
		data.position_x + data.width > data_target.position_x &&
		data.position_y < data_target.position_y + data_target.height &&
		data.position_y + data.height > data_target.position_y)
	{
		if (data.type != 0 && data_target.type == 0)
		{
			Entity::set_damage(data_target, data.damage);
			isAlive = false;
		}
		else if (data.type == 0 && data_target.type >= 2) {
			Entity::set_damage(data_target, data.damage);
			isAlive = false;
		}
	}
}
