#ifndef BasicGun_H
#define BasicGun_H

#include <AzulCore.h>

#include "Gun.h"
#include "Team.h"

class BasicBulletFactory;

class BasicGun : public Gun
{
public:

	BasicGun(Entity* bulletSource);
	BasicGun(const BasicGun&) = delete;
	BasicGun& operator = (const BasicGun&) = delete;
	~BasicGun();

	void FireBullet(Transform* source, Transform* target) override;

private:

	const float bulletHeight = 0.6f;
	const float bulletOffset = 0.4f;

	const Matrix leftOffset = Matrix(TRANS, -bulletOffset, bulletHeight, 0);
	const Matrix rightOffset = Matrix(TRANS, bulletOffset, bulletHeight, 0);
};

#endif