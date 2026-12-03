#ifndef BasicBulletFactory_H
#define BasicBulletFactory_H

#include <AzulCore.h>
#include <list>

#include "Team.h"

class Bullet;
class BasicBullet;

class BasicBulletFactory
{
public:

	using StorageList = std::list<BasicBullet*>;

	static BasicBulletFactory* Instance();
	static void Free();
	static bool Exists();

	static void SpawnBullet(Matrix rotTrans, TeamID team);
	static void RecallBullets();
	static void Recycle(BasicBullet* b);

private:

	BasicBulletFactory();
	BasicBulletFactory(const BasicBulletFactory&) = delete;
	BasicBulletFactory& operator = (const BasicBulletFactory&) = delete;
	~BasicBulletFactory();

	StorageList m_active;
	StorageList m_pool;

	static BasicBulletFactory* p_instance;

};

#endif