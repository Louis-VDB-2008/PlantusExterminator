#include "Bramble.h"

bool Bramble::Update(Entity::entityData& data)
{
	timer_life -= 1;
	return false;
}

void Bramble::Move(float deltaTime, const int dx, const int dy, Entity::entityData& data)
{
	while (data.position_x > 0) {
		data.position_x += 1* data.speed;
	}
}

void Bramble::collisionDetection(Entity::entityData& data, Entity::entityData& data_target)
{
	if (data.position_x >= data_target.position_x &&
		data.position_y < data_target.position_y + data_target.height &&
		data.position_y + data.height > data_target.position_y)
	{
		if (data.type == 0)
		{
			Entity::set_damage(data_target, data.damage);
		}
	}
}

Entity::entityData Bramble::init_bramble(int y)
{
	Entity::entityData brambleData{
		800, // x position Bramble (left of the map)
		y, // define when boss attack
		800,
		10,
		0.03f, // speed of the bullet (need to adjust)
		1, //not used
		2, // damage of the bramble
		1  //type not used
	};
	return brambleData;
}
