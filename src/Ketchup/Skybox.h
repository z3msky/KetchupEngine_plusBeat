#ifndef Skybox_H
#define Skybox_H

#include <AzulCore.h>

#include "Entity.h"

class Skybox : public Entity
{
public:

	Skybox() = delete;
	Skybox(const Skybox&) = delete;
	Skybox& operator = (const Skybox&) = delete;
	~Skybox();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Constructor. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="tex">	A pointer to the skybox texture. </param>
	/// <param name="len">	The length of one m_side of the Skybox. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	Skybox(Texture* tex, float len);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Sets an Entity to always center the Skybox around. </summary>
	///
	/// <remarks>	Haru, 3/25/2023. </remarks>
	///
	/// <param name="target">	The target for the Skybox position. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void CenterAround(Entity* target);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Removes target entity and freezes position. </summary>
	///
	/// <remarks>	Haru, 3/25/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void FreezePosition();

protected:

	GraphicsObject_TextureFlat* pGObj_Skybox;

private:

	void EnterScene() override;
	void ExitScene() override;

	void Update() override;
	void Draw() override;

	Model* BuildModel(float len);

	Entity* p_target;

	Model* p_model;

};

#endif