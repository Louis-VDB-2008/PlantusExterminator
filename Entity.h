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
		float width;
		float height;
		float speed;
		float life;
		float damage;
		float type; // 0 = player, 2-6 = enemy (2 = classic, 3 = double, 4 = fast, 5 = tank, 6 = boss), 1 = bullet enemy
		int etat = 0; //0 = Idle, 1 = Attaque; 2 = Hurt; 3 = Mort
		float timer = 0;
		bool animationFinished = false;
	};


	Entity() {};
	virtual ~Entity() = default;
	virtual bool Update(entityData& data) = 0;
	virtual void Move(float deltaTime, const int dx, const int dy, entityData& data) = 0;
	virtual void collisionDetection(entityData& data, entityData& data_target) = 0;
	
	//getter
	float getLife(entityData& data);
	bool isAlive(entityData& data);
	float getPosition(entityData& data);

	void set_damage(entityData& data, float damage);
	float heal(entityData& data, int heal);

};