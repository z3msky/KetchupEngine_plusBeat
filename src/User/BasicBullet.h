#ifndef BASICBULLET_H
#define BASICBULLET_H

#include "Entity.h"
#include "Team.h"

class BasicBulletFactory;
class BulletExpireAlarm;
class Tank;
class Wall;

class BasicBullet : public Entity
{
public:

	const int m_damage = 10;
	const float m_bulletSpeed = 20;

	BasicBullet();
	BasicBullet(const BasicBullet&) = delete;
	BasicBullet& operator = (const BasicBullet&) = delete;
	~BasicBullet();

	void EnterScene() override;
	void ExitScene() override;

	void Update() override;
	void Draw() override;

	void Collide(Tank* tank);
	void Collide(Wall* wall);
	void CollideTerrain();

	void SetTeam(TeamID team);

private:

	BulletExpireAlarm* p_expireAlarm;
	TeamID m_team;

	GraphicsObject_TextureLight* pGObj_BasicBulletLight;

};

#endif