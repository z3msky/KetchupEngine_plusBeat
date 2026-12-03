#include "BasicGun.h"
#include "BasicBulletFactory.h"

BasicGun::BasicGun(Entity* bulletSource)
	: Gun(bulletSource)
{

}

BasicGun::~BasicGun()
{

}

void BasicGun::FireBullet(Transform* source, Transform* target)
{
	// get pos
	Vect Pos = source->GetPos();
	
	// calc forward vector
	Vect fwd = target->GetPos() - Pos;
	fwd.norm();
	
	Vect up(0.0f, 1.0f, 0.0f);

	// Build matrices
	Matrix rot = Matrix(RotOrientType::ROT_ORIENT, fwd, up);
	Matrix trans(TRANS, Pos);
	Matrix rotTrans = rot * trans;

	//Spawn bullet
	BasicBulletFactory::SpawnBullet(leftOffset * rotTrans, m_team);
	BasicBulletFactory::SpawnBullet(rightOffset * rotTrans, m_team);
}