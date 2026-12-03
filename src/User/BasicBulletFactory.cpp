#include "BasicBulletFactory.h"
#include "BasicBullet.h"

BasicBulletFactory* BasicBulletFactory::p_instance;

BasicBulletFactory* BasicBulletFactory::Instance()
{
	if (!p_instance) p_instance = new BasicBulletFactory();
	return p_instance;
}

void BasicBulletFactory::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

bool BasicBulletFactory::Exists()
{
	return p_instance != nullptr;
}

BasicBulletFactory::BasicBulletFactory()
{
}

BasicBulletFactory::~BasicBulletFactory()
{
	for each (BasicBullet * b in m_active)
	{
		delete b;
	}
	for each (BasicBullet * b in m_pool)
	{
		delete b;
	}
}

void BasicBulletFactory::SpawnBullet(Matrix rotTrans, TeamID team)
{
	BasicBulletFactory* ins = Instance();
	BasicBullet* bullet;

	if (ins->m_pool.size() > 0)
	{
		// if bullet is pooled get one
		bullet = ins->m_pool.front();
		ins->m_pool.pop_front();
	}
	else
	{
		// otherwise create one
		bullet = new BasicBullet();
	}

	// set up bullet
	bullet->GetTransform().SetRotTrans(rotTrans);
	bullet->SetTeam(team);
	bullet->SubmitSceneEntry();

	// add to active
	ins->m_active.push_back(bullet);

	//Trace::out("active: %d          pool: %d\n", ins->m_active.size(), ins->m_pool.size());
}

void BasicBulletFactory::Recycle(BasicBullet* b)
{
	if (Exists())
	{
		BasicBulletFactory* ins = Instance();

		ins->m_active.remove(b);
		ins->m_pool.push_back(b);
	}
	else
	{
		delete b;
	}
	

	//Trace::out("active: %d          pool: %d\n", ins->m_active.size(), ins->m_pool.size());
}

void BasicBulletFactory::RecallBullets()
{
	BasicBulletFactory* ins = Instance();

	//StorageList recall(ins->m_active);
	for each (BasicBullet * b in ins->m_active)
	{
		b->SubmitSceneExit();
	}
}