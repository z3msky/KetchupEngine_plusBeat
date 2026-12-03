#ifndef Rocketbehavior_H
#define Rocketbehavior_H

class Rocket;

class RocketBehavior
{
public:

	RocketBehavior() {};
	RocketBehavior(const RocketBehavior&) = delete;
	RocketBehavior& operator = (const RocketBehavior&) = delete;
	virtual ~RocketBehavior() {};

	virtual void Update(Rocket* behavior) = 0;
	virtual RocketBehavior* NextBehavior(Rocket* rocket) = 0;

private:
};

#endif