#include "RocketGun.h"
#include "RocketFactory.h"

RocketGun::RocketGun(Entity* bulletSource)
	: Gun(bulletSource)
{

}

RocketGun::~RocketGun()
{

}

void RocketGun::FireBullet(Transform* source, Transform* target)
{

	Vect sourcePos = source->GetPos();

	// get vect towards target
	Vect fwd = target->GetPos() - sourcePos;
	fwd.norm();

	// fwd is Y vect
	Vect up(0, 1, 0);

	// Build matrices
	Matrix rot = Matrix(RotOrientType::ROT_ORIENT, fwd, up);
	Matrix trans(TRANS, sourcePos);
	Matrix rotTrans = rot * trans;

	rotTrans = Matrix(RotAxisAngleType::ROT_AXIS_ANGLE, Vect(1, 0, 0), -3.1415f / 2) * rotTrans; // face it directly up from gun

	//Spawn bullet
	RocketFactory::SpawnRocket(rotTrans, target->GetPos());
}