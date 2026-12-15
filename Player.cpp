#include "Player.h"

bool Player::Update(Entity::entityData& data)
{
	if (!isAlive(data))
	{
		isDead = true;
		return false;
	}
	return true;
}

void Player::Move(float deltaTime, const int dx, const int dy, Entity::entityData& data_P)
{
    double longueur = std::sqrt(dx * dx + dy * dy);
    if (longueur > 0.0f) {
        data_P.position_x += dx / longueur * data_P.speed * deltaTime;
        data_P.position_y += dy / longueur * data_P.speed * deltaTime;
    }



    //data_P.position_x = std::clamp(data_P.position_x, 0.0f, 800.0f - data_P.width);
    // data_P.position_y = std::clamp(data_P.position_y, 0.0f, 600.0f - data_P.height);
}

void Player::collisionDetection(Entity::entityData& data, Entity::entityData& data_target)
{
	if (data.position_x < data_target.position_x + data_target.width &&
		data.position_x + data.width > data_target.position_x &&
		data.position_y < data_target.position_y + data_target.height &&
		data.position_y + data.height > data_target.position_y)
	{
		Entity::set_damage(data_target, data.damage);
	}
}

void Player::change_weapon(Entity::entityData& data)
{
	if (data.damage <= 10) {
		data.damage += 3;
		if (data.damage < 10) {
			data.damage = 10;
		}
	}
}


Entity::entityData Player::shoot(Entity::entityData data_P)
{
	Entity::entityData bulletData{
		data_P.position_x + data_P.width / 2, // x position of the bullet (centered on the player)
		data_P.position_y, // top of the player
		50,
		100,
		500.0f, // speed of the bullet
		1, //not used
		data_P.damage, // damage of the bullet (same as player)
		0
	};
    return bulletData;
}

Entity::entityData Player::initializePlayer(float x, float y, float width, float height, float speed, float life, float damage)
{
    entityData data_P {
        x, y, width, height, speed, life, damage, 0
    };
	return data_P;
}

