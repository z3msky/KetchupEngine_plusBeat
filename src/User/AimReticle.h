#ifndef AimReticle_H
#define AimReticle_H

#include "Entity.h"
#include "AzulCore.h"

class KSprite;
class Tank;

class AimReticle : public Entity
{
public:

	AimReticle();
	AimReticle(const AimReticle&) = delete;
	AimReticle& operator = (const AimReticle&) = delete;
	~AimReticle();

	void EnterScene() override;
	void ExitScene() override;

	void Update() override;
	void Draw2D() override;

	void SetTank(Tank* tank);

private:

	KSprite* p_crossHair;
	Tank* p_tank;

	const float m_hoverHeight = 1;
	float m_rot;

};

#endif