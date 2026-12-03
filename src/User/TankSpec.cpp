#include "TankSpec.h"

const int TankTypes::NUM_TANKS;
TankSpec TankTypes::m_specs[TankTypes::NUM_TANKS];

void TankTypes::BuildDB()
{
	m_specs[0] =
	{
	"Basic Tank",
	10, 10, 1.5f,
	1.5f,
	100};

	m_specs[1] =
	{
	"Glass Speeder",
	15, 18, 1.5f,
	1.5f,
	50
	};

	m_specs[2] =
	{
	"The Heavy",
	7, 6, 1.5f,
	1.2f,
	180
	};
}

const TankSpec& TankTypes::GetSpec(int i)
{
	assert(i < NUM_TANKS&& i >= 0 && "Invalid tank spec number");

	return m_specs[i];
}