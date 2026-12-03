#ifndef ClimbRocketbehavior_H
#define ClimbRocketbehavior_H

#include "RocketBehavior.h"
#include "AimRocketBehavior.h"

class ClimbRocketBehavior : public RocketBehavior
{
public:

	ClimbRocketBehavior() {};
	ClimbRocketBehavior(const ClimbRocketBehavior&) = delete;
	ClimbRocketBehavior& operator = (const ClimbRocketBehavior&) = delete;
	~ClimbRocketBehavior() {};

	void Update(Rocket* rocket) override;
	RocketBehavior* NextBehavior(Rocket* rocket) override;

private:

	static AimRocketBehavior m_aim;

};

#endif