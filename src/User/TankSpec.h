#ifndef TankSpec_H
#define TankSpec_H

struct TankSpec
{
	std::string name = "Tank Name";
	float max_velocity = 10;
	float acceleration = 10;
	float weight = 10;
	float rot_ang = 1.5;

	int max_health = 100;
};

class TankTypes
{
public:

	static const int NUM_TANKS = 3;

	static void BuildDB();
	static const TankSpec& GetSpec(int i);

private:

	static TankSpec m_specs[NUM_TANKS];

};

#endif