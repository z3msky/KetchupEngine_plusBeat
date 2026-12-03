#ifndef Wall_H
#define Wall_H

#include <AzulCore.h>

#include "Entity.h"

class Wall : public Entity
{
public:

	Wall() = delete;
	Wall(const Wall&) = delete;
	Wall& operator = (const Wall&) = delete;
	~Wall();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Constructor. </summary>
	///
	/// <remarks>	Haru, 6/3/2023. </remarks>
	///
	/// <param name="tex">	A pointer to the wall's texture. </param>
	/// <param name="p1">	The first point to connect with the wall. </param>
	/// <param name="p2">	The second point to connect with the wall. </param>
	/// <param name="height">	The height of the wall. </param>
	/// <param name="thickness">	The thickness of the wall. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	Wall(Texture* tex, const Vect& p1, const Vect& p2, float height, float thickness);


	virtual void Collide(Collidable* other) { other; };

protected:

	Model* p_model;
	GraphicsObject_TextureFlat* pGObj_Wall;

private:

	float m_len;
	float m_thick;
	float m_height;

	void EnterScene() override;
	void ExitScene() override;

	void Draw() override;

	Model* BuildModel();
};

#endif