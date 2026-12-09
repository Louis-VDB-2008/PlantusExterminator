#pragma once
#include <cmath>
#include <vector>
class Entity
{
public:

	struct entityData
	{
		int position_x;
		int position_y;
		int width;
		int height;
		float speed;
		int life;
		int damage;
		int type; // 0 = player, 2-6 = enemy, 1 = bullet enemy
	};


	Entity() {};
	~Entity() {};
	virtual bool Update(float deltaTime, entityData& data) = 0;
	virtual void Move(float deltaTime, const float dx, const float dy, entityData& data) = 0;
	virtual void collisionDetection(entityData& data, entityData& data_target) = 0;
	
	//getter
	int getLife(entityData& data);
	bool isAlive(entityData& data);
	int getPosition(entityData& data);

	void set_damage(entityData& data, int damage);
	int heal(entityData& data, int heal);

};