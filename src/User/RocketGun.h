#ifndef RocketGun_H
#define RocketGun_H

#include <AzulCore.h>

#include "Gun.h"

class RocketFactory;

class RocketGun : public Gun
{
public:

	RocketGun(Entity* bulletSource);
	RocketGun(const RocketGun&) = delete;
	RocketGun& operator = (const RocketGun&) = delete;
	~RocketGun();

	void FireBullet(Transform* source, Transform* target) override;

private:

};

#endif