#include "Player.h"

void Player::Update(float deltaTime, Entity::entityData& data)
{
	if (!isAlive(data))
	{
		bool isDead = true;
	}
}

void Player::Move(float deltaTime, const float dx, const float dy, Entity::entityData& data_P)
{
    const float longueur = std::sqrt(dx * dx + dy * dy);
    if (longueur > 0.0f) {
        data_P.position_x += dx / longueur * data_P.speed * deltaTime;
        data_P.position_y += dy / longueur * data_P.speed * deltaTime;
    }



    //data_P.position_x = std::clamp(data_P.position_x, 0.0f, 800.0f - data_P.width);
    // data_P.position_y = std::clamp(data_P.position_y, 0.0f, 600.0f - data_P.height);
}

void Player::Attack(float deltaTime, entityData data_P, entityData data_target)
{
    //bullet type dans game
    //bullet type = 1 (joueur)
}

Entity::entityData Player::shoot(float deltaTime, Entity::entityData data_P)
{
	Entity::entityData bulletData{
		data_P.position_x + data_P.width / 2, // x position of the bullet (centered on the player)
		data_P.position_y, // top of the player
		5,
		10,
		500.0f, // speed of the bullet
		1, //not used
		data_P.damage, // damage of the bullet (same as player)
		1 // type of the bullet (1 = player)
	};
    return bulletData;
}

Entity::entityData Player::initializePlayer(int x, int y, int width, int height, float speed, int life, int damage)
{
    entityData data_P {
        x, y, width, height, speed, life, damage, 0
    };
	return data_P;
}

