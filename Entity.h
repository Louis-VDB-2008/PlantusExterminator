#pragma once
#include <cmath>
#include <vector>
class Entity
{
public:

	struct entityData
	{
		float position_x;
		float position_y;
		int width;
		int height;
		float speed;
		int life;
		int damage;
		int type; // 0 = player, 2-6 = enemy (2 = classic, 3 = double, 4 = fast, 5 = tank, 6 = boss), 1 = bullet enemy
	};


	Entity() {};
	~Entity() {};
	virtual bool Update(entityData& data) = 0;
	virtual void Move(float deltaTime, const float dx, const float dy, entityData& data) = 0;
	virtual void collisionDetection(entityData& data, entityData& data_target) = 0;
	
	//getter
	int getLife(entityData& data);
	bool isAlive(entityData& data);
	int getPosition(entityData& data);

	void set_damage(entityData& data, int damage);
	int heal(entityData& data, int heal);

};