#include "Player.h"

void Player::Update(float deltaTime)
{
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

void Player::Attack(float deltaTime, entityData data_P)
{
}

Entity::entityData Player::initializePlayer(int x, int y, int width, int height, float speed, int life, int damage)
{
    entityData data_P {
        x, y, width, height, speed, life, damage
    };
	return data_P;
}

