#ifndef AimRocketbehavior_H
#define AimRocketbehavior_H

#include "RocketBehavior.h"
#include "FireRocketBehavior.h"

class AimRocketBehavior : public RocketBehavior
{
public:

	AimRocketBehavior() {};
	AimRocketBehavior(const AimRocketBehavior&) = delete;
	AimRocketBehavior& operator = (const AimRocketBehavior&) = delete;
	~AimRocketBehavior() {};

	void Update(Rocket* rocket) override;
	RocketBehavior* NextBehavior(Rocket* rocket) override;

private:

	static FireRocketBehavior m_fire;
};

#endif