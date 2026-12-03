#ifndef Obstacle_H
#define Obstacle_H

#include "Entity.h"

class Tank;
class BasicBullet;

class Obstacle : public Entity
{
public:

	Obstacle();
	Obstacle(const Obstacle&) = delete;
	Obstacle& operator = (const Obstacle&) = delete;
	~Obstacle();

	virtual void SetupGObj() {};

	void EnterScene() override;
	void ExitScene() override;

	void Draw() override;

	void Collide(Tank* t);
	void Collide(BasicBullet* b);

protected:

	GraphicsObject* pGObj_Obstacle;

};

#endif