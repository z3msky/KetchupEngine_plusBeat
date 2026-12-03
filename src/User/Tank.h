#ifndef TANK_H
#define TANK_H

#include <string>

#include "Entity.h"
#include "Team.h"
#include "TankMovementInput.h"

#include "TankSpec.h"

class ColTestTank;
class TankController;
class Gun;
class BasicBullet;
class WorldPlane;
class Gauge;
class SceneChangeTrigger;
class Terrain;
class Plane;
class Wall;
class Obstacle;

class Tank : public Entity
{
public:

	Tank();
	Tank(const Tank&) = delete;
	Tank& operator = (const Tank&) = delete;
	~Tank();

	void AttachController(TankController* controller);

	void SetSpec(const TankSpec& spec);
	const TankSpec& GetSpec();

	void SetTerrain(Terrain* t);
	void SetRespawn(Matrix spawn);
	void SetInputStruct(TankMovementInput in);

	void EnterScene() override;
	void ExitScene() override;

	void Update() override;
	void Draw() override;

	void KeyPressed(AZUL_KEY k);

	void Collide(Tank* t);
	void Collide(Wall* w);
	void Collide(Obstacle* o);
	void CollideTerrain();
	void Collide(ColTestTank* t);
	void Collide(BasicBullet* t);
	void Collide(SceneChangeTrigger* s) { s; };

	void GetHealth(int& health, int& max);

	void Respawn();
	void Damage(int dmg, Vect sourcePos);
	void Death();

	void PrimaryFire();
	void SecondaryFire();

	bool IsPlayerTank();
	TeamID GetTeam();

	const Plane& GetFiringPlane();

private:

	TankSpec m_spec;
	TeamID m_team;
	Terrain* p_terrain;

	int m_health;
	float m_velocity;
	Matrix m_lastRotTrans;
	Matrix m_respawn;
	Plane* p_firingPlane;

	TankMovementInput m_moveInput;

	Gun* p_primaryGun;
	Gun* p_secondaryGun;

	TankController* p_controller;
	TankController* p_nullController;

	GraphicsObject_TextureLight* pGObj_TankLight;

	void BounceOff(Entity* other, bool bounceNoMatterWhat = true);

};

#endif