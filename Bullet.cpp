#include "Bullet.h"

bool Bullet::Update(float deltaTime, Entity::entityData& data)
{
	if(data.position_x < 0 || data.position_x > 800 || data.position_y < 0 || data.position_y > 600)
	{
		Bullet::~Bullet();
		return true;
	}
	return false;
}

void Bullet::Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_B)
{
	if (dx == 0 && dy == 0)
	{
		data_B.position_x += data_B.speed * deltaTime;
	}
	else
	{
		const float longueur = std::sqrt(dx * dx + dy * dy);
		data_B.position_x += dx / longueur * data_B.speed * deltaTime;
		data_B.position_y += dy / longueur * data_B.speed * deltaTime;
	}
}

void Bullet::collisionDetection(Entity::entityData& data, Entity::entityData& data_target)
{
}
