#ifndef FireRocketbehavior_H
#define FireRocketbehavior_H

#include "RocketBehavior.h"

class FireRocketBehavior : public RocketBehavior
{
public:

	FireRocketBehavior() {};
	FireRocketBehavior(const FireRocketBehavior&) = delete;
	FireRocketBehavior& operator = (const FireRocketBehavior&) = delete;
	~FireRocketBehavior() {};

	void Update(Rocket* rocket) override;
	RocketBehavior* NextBehavior(Rocket* rocket) override;

private:
};

#endif