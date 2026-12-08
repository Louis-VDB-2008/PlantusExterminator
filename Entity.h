#pragma once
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
	};


	Entity() {};
	~Entity() {};
	virtual void Update(float deltaTime) = 0;
	virtual void Move(float deltaTime, const float dx, const float dy, entityData& data) = 0;
	virtual void Attack(float deltaTime, entityData data) = 0;
	
	//getter
	int getLife(entityData& data);
	bool isAlive(entityData& data);
	int getPosition(entityData& data);
	void setPosition(entityData& data, int x, int y); //pas sur si c utile

	int set_damage(entityData& data, int damage);
	int heal(entityData& data, int heal);

};