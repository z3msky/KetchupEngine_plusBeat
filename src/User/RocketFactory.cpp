#include "RocketFactory.h"
#include "Rocket.h"

ClimbRocketBehavior RocketFactory::m_initialBehavior;
RocketFactory* RocketFactory::p_instance;

RocketFactory* RocketFactory::Instance()
{
	if (!p_instance) p_instance = new RocketFactory();
	return p_instance;
}

void RocketFactory::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

RocketFactory::RocketFactory()
{
}

RocketFactory::~RocketFactory()
{
	for each (Rocket * r in m_active)
	{
		delete r;
	}

	for each (Rocket * r in m_pool)
	{
		delete r;
	}
}

void RocketFactory::SpawnRocket(Matrix rotTrans, Vect targetPos)
{

	RocketFactory* ins = Instance();
	Rocket* rocket;

	if (ins->m_pool.size() > 0)
	{
		// if bullet is pooled get one
		rocket = ins->m_pool.front();
		rocket->SubmitSceneEntry();
		ins->m_pool.pop_front();
	}
	else
	{
		// otherwise create one
		rocket = new Rocket();
	}

	// set up bullet
	rocket->GetTransform().SetRotTrans(rotTrans);
	rocket->SetTarget(targetPos);
	rocket->SetBehavior(&m_initialBehavior);

	// add to active
	ins->m_active.push_back(rocket);

	//Trace::out("active: %d          pool: %d\n", ins->m_active.size(), ins->m_pool.size());
	//Trace::out("active: %d ####################################\n", ins->m_active.size());
}

void RocketFactory::Recycle(Rocket* r)
{
	RocketFactory* ins = Instance();

	ins->m_active.remove(r);
	ins->m_pool.push_back(r);

	//Trace::out("active: %d          pool: %d\n", ins->m_active.size(), ins->m_pool.size());
	//Trace::out("active: %d ####################################\n", ins->m_active.size());
}

void RocketFactory::RecallBullets()
{
	RocketFactory* ins = Instance();

	StorageList recall(ins->m_active);
	for each (Rocket * r in recall)
	{
		r->SubmitSceneExit();
	}
}