#ifndef RocketFactory_H
#define RocketFactory_H

#include <AzulCore.h>
#include <list>

#include "ClimbRocketBehavior.h"

class Rocket;

class RocketFactory
{
public:

	using StorageList = std::list<Rocket*>;

	static RocketFactory* Instance();
	static void Free();

	static void SpawnRocket(Matrix rotTrans, Vect targetPos);
	static void RecallBullets();
	static void Recycle(Rocket* r);

private:

	RocketFactory();
	RocketFactory(const RocketFactory&) = delete;
	RocketFactory& operator = (const RocketFactory&) = delete;
	~RocketFactory();

	StorageList m_active;
	StorageList m_pool;

	static ClimbRocketBehavior m_initialBehavior;
	static RocketFactory* p_instance;

};

#endif