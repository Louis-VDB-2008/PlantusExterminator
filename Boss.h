#pragma once
#include "Enemy.h"
#include "Bullet.h"
class Boss : public Enemy
{
public:
	Boss(Entity::entityData data) : Enemy(data) {};
	~Boss() {};
	void Move(float deltaTime, const int dx, const int dy, Entity::entityData& data_E) override {};
	bool Update(Entity::entityData& data) override;
	
	Entity::entityData shoot(Entity::entityData data_E) override;
	Entity::entityData second_shoot(Entity::entityData data_E) override;
	Entity::entityData big_shoot(Entity::entityData data_E);
	void Slow(Entity::entityData& data_target);

	std::vector<Bullet> Attaque(Entity::entityData& data, Entity::entityData& data_target, std::vector<Bullet> bullet);   //call diferent pattern based on the actual state

	std::vector<Bullet> attack_phase1(Entity::entityData& data, std::vector<Bullet> bullet);
	std::vector<Bullet> attack_phase2(Entity::entityData& data, Entity::entityData& data_target, std::vector<Bullet> bulletV);

	Entity::entityData Boss_data{ 800, 300, 50, 250, 0, 200, 3, 6 };

	int timer_move = 90;
	bool Boss_Dead = false;
	int Phase = 1;

	enum Action
	{
		IDLE,
		ATTACK,
		SLOW
	};
};