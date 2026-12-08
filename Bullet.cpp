#include "Bullet.h"

void Bullet::Update(float deltaTime, Entity::entityData& data)
{
	if(data.position_x < 0 || data.position_x > 800 || data.position_y < 0 || data.position_y > 600)
	{
		Bullet::~Bullet();
	}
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

void Bullet::Attack(float deltaTime, Entity::entityData data_B, Entity::entityData data_target)
{
	if(data_B.type != data_target.type )
	{
		Entity::set_damage(data_target, data_B.damage);
		Bullet::~Bullet();
	}
}
