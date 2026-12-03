#ifndef Explosion_H
#define Explosion_H

#include "Entity.h"

class ExplosionFactory;
class ExplosionBehavior;
class Tank;

class Explosion : public Entity
{
public:

	Explosion() {};
	Explosion(const Explosion&) = delete;
	Explosion& operator = (const Explosion&) = delete;
	~Explosion() {};

	void EnterScene() override {};
	void ExitScene() override {};

	void Update() override {};
	void Draw() override {};

	void Collide(Tank* t) { t; };

private:

	GraphicsObject_TextureLight* pGObj_ExplosionLight;
};

#endif