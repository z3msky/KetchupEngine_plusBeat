#ifndef DamageIndicator_H
#define DamageIndicator_H

#include "Entity.h"

class Tank;

class DamageIndicator : public Entity
{
public:

	const float m_maxSize = 100;

	DamageIndicator();
	DamageIndicator(const DamageIndicator&) = delete;
	DamageIndicator& operator = (const DamageIndicator&) = delete;
	~DamageIndicator();

	void EnterScene() override;
	void ExitScene() override;

	void Update() override;
	void Draw() override;

	void SetTank(Tank* tank);
	void AddDamage(int dmg, const Vect& sourcePos);

private:

	GraphicsObject_TextureFlat* pGObj_DamageIndicator;

	Tank* p_tank;

	float m_intensity;

	Matrix m_rotTrans;
	Matrix m_scale;
	Matrix m_offset;
	
};

#endif