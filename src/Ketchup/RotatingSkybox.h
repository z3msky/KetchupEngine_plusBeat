#ifndef RotatingSkybox_H
#define RotatingSkybox_H

#include <AzulCore.h>

#include "Skybox.h"

class RotatingSkybox : public Skybox
{
public:

	RotatingSkybox() = delete;
	RotatingSkybox(const RotatingSkybox&) = delete;
	RotatingSkybox& operator = (const RotatingSkybox&) = delete;
	~RotatingSkybox();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Constructor. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="tex">	A pointer to the RotatingSkybox texture. </param>
	/// <param name="len">	The length of one m_side of the RotatingSkybox. </param>
	/// <param name="speed">	The rotation speed of the RotatingSkybox. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	RotatingSkybox(Texture* tex, float len, float speed);

	void SetRotSpeed(float speed);

private:

	float m_rotSpeed;

	void Update() override;

};

#endif