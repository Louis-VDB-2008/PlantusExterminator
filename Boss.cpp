#include "Boss.h"

Entity::entityData Boss::shoot(Entity::entityData data_E)
{
	Entity::entityData bulletData{
		data_E.position_x + data_E.width / 2, // x position of the bullet (centered on the enemy)
		data_E.position_y + rand() % static_cast<int>(data_E.height) / 2, // random number between top and bottom of enemi
		15,
		40,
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
		enemyDead = true;
		return false;
	}

	if (data.life <= 100)
	{
		Phase = 2;
	}

	return true;
}

Entity::entityData Boss::second_shoot(Entity::entityData data_E)			//fast shot
{
	Entity::entityData bulletData{
		data_E.position_x + data_E.width / 2,
		data_E.position_y + rand() % static_cast<int>(data_E.height) / 2,
		15,
		40,
		700.0f,
		1,
		data_E.damage,
		1
	};
	return bulletData;
}

Entity::entityData Boss::big_shoot(Entity::entityData data_E)
{
	Entity::entityData bulletData{
		data_E.position_x + data_E.width / 2,
		data_E.position_y + rand() % static_cast<int>(data_E.height) / 2,
		600,
		70,
		100.0f,
		1,
		data_E.damage + 1,
		1
	};
	return bulletData;
}

void Boss::Slow(Entity::entityData& data_target)
{
	data_target.speed -= 10.0f;

	if (data_target.speed < 20.0f)
	{
		data_target.speed = 20.0f;
	}
}

std::vector<Bullet> Boss::Attaque(
	Entity::entityData& data,
	Entity::entityData& data_target,
	std::vector<Bullet> bullet)
{
	if (!Update(data))
	{
		return bullet;
	}

	data.etat = ATTACK;
	data.timer = 0;

	switch (Phase)
	{
	case 1:
		return attack_phase1(data, bullet);

	case 2:
		return attack_phase2(data, data_target, bullet);
	}

	return bullet;
}

std::vector<Bullet> Boss::attack_phase1(Entity::entityData& data, std::vector<Bullet> bulletV)
{
	int attack_chosen = rand() % 100;  //randomizing the pattern
	if (attack_chosen <= 40) {         // 40% to shoot 5 projectile
		Entity::entityData bulletD;
		for (int i = 0; i < 5; i++) {
			bulletD = Boss::shoot(data);
			Bullet bullet(bulletD);
			bulletV.push_back(bullet);
		}
		return bulletV;
	}
	else if (attack_chosen <= 60 && attack_chosen > 40) {  //20% to cast a bramble
		Entity::entityData bulletD;
		for (int i = 0; i < 2; i++) {
			bulletD = Boss::big_shoot(data);
			Bullet bullet(bulletD);
			bulletV.push_back(bullet);
		}
		return bulletV;
	}
	else if (attack_chosen <= 90 && attack_chosen > 60) {  // 30% to shoot fast projectile
		Entity::entityData bulletD;
		for (int i = 0; i < 3; i++) {
			bulletD = Boss::second_shoot(data);
			Bullet bullet(bulletD);
			bulletV.push_back(bullet);
		}
		return bulletV;
	}
	return bulletV;
}

std::vector<Bullet> Boss::attack_phase2(Entity::entityData& data, Entity::entityData& data_target, std::vector<Bullet> bulletV)
{
	int attack_chosen = rand() % 100;
	if (attack_chosen <= 30) {         // 30% to shoot 5 projectile (10% less)
		Entity::entityData bulletD;
		for (int i = 0; i < 5; i++) {
			bulletD = Boss::shoot(data);
			Bullet bullet(bulletD);
			bulletV.push_back(bullet);
		}
		return bulletV;
	}
	else if (attack_chosen <= 60 && attack_chosen > 40) {  //20% to cast a bramble
		Entity::entityData bulletD;
		for (int i = 0; i < 4; i++) {
			bulletD = Boss::big_shoot(data);
			Bullet bullet(bulletD);
			bulletV.push_back(bullet);
		}
		return bulletV;
	}
	else if (attack_chosen <= 80 && attack_chosen > 60) {  // 20% to shoot fast projectile (+2)
		Entity::entityData bulletD;
		for (int i = 0; i < 5; i++) {
			bulletD = Boss::second_shoot(data);
			Bullet bullet(bulletD);
			bulletV.push_back(bullet);
		}
		return bulletV;
	}
	else if (attack_chosen <= 90 && attack_chosen > 80)
	{
		Boss::Slow(data_target);

		data.etat = SLOW;
		data.timer = 0;
	}
	else if (attack_chosen <= 100 && attack_chosen > 90) {  // 10% to cast 2 bramble
		Entity::entityData bulletD;
		for (int i = 0; i < 6; i++) {
			bulletD = Boss::big_shoot(data);
			Bullet bullet(bulletD);
			bulletV.push_back(bullet);
		}
		return bulletV;
	}
	return bulletV;
}
