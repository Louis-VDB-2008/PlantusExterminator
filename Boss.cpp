#include "Boss.h"

Entity::entityData Boss::shoot(Entity::entityData data_E)
{
	Entity::entityData bulletData{
		data_E.position_x + data_E.width / 2, // x position of the bullet (centered on the enemy)
		data_E.position_y + rand() % static_cast<int>(data_E.height) / 2, // random number between top and bottom of enemi
		5,
		10,
		400.0f,
		1,
		data_E.damage, // damage of the bullet (same as enemy)
		1  //type = 1 for enemy bullet
	};
	return bulletData;
}

bool Boss::Update(Entity::entityData& data)
{
	if (!isAlive(data))
	{
		Boss_Dead = true;
		return false;
	}

	//change boss difficulty based on his life
	float life = Entity::getLife(Boss_data);
	if (life <= 150) {
		Phase += 1;
	}
	else if (life <= 100) {
		Phase += 1;
	}
}

Entity::entityData Boss::second_shoot(Entity::entityData data_E)			//fast shot
{
	Entity::entityData bulletData{
		data_E.position_x + data_E.width / 2,
		data_E.position_y + rand() % static_cast<int>(data_E.height) / 2,
		5,
		10,
		700.0f,
		1,
		data_E.damage,
		1
	};
	return bulletData;
}


std::vector<Bullet> Boss::Attaque(Entity::entityData& data)
{
	switch (Phase) {
		case 1:{
			
		}
	}

	std::vector<Bullet> Boss_bulletData{};
	Boss_bulletData.push_back(data);
	return Boss_bulletData;
}

void Boss::attack_phase1(Entity::entityData& data)
{
	int attack_chosen = rand() % 100;  //randomizing the pattern
	if (attack_chosen <= 40) {         // 40% to shoot 5 projectile
		for (int i = 0; i < 5; i++) {
			Boss::shoot(data);
		}
	}
	else if (attack_chosen <= 60 && attack_chosen > 40) {  //20% to cast a bramble
			Bramble bramble1;
			bramble1.init_bramble(data.position_y + rand() % static_cast<int>(data_E.height) / static_cast<float>(2));
	}
	else if (attack_chosen <= 90 && attack_chosen > 60) {  // 30% to shoot fast projectile
		for (int i = 0; i < 3; i++) {
			Boss::second_shoot(data);
		}
	}
}
