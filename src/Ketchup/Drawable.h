#ifndef DRAWABLE_H
#define DRAWABLE_H

#include "DrawableManager.h"
#include "RegistrationState.h"

class DrawRegistrationCommand;
class DrawDeregistrationCommand;

class Drawable
{
public:

	Drawable();
	Drawable(const Drawable&) = delete;
	Drawable& operator = (const Drawable&) = delete;
	virtual ~Drawable();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Draws this Drawable's 3D GraphicsObjects. User should override this method as necessary. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void Draw() {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Draws this Drawable's 2D KSprites. User should override this method as necessary. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void Draw2D() {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit draw registration to the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitRegistration();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit draw deregistration from the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitDeregistration();


private:

	// info for manager registration
	RegistrationState m_drRegState;
	DrawableManager::StorageListRef m_deregRef;

	DrawRegistrationCommand* p_regCmd;
	DrawDeregistrationCommand* p_deregCmd;

	// Attorney Access
	friend class DrawableAttorney;
	DrawableManager::StorageListRef GetDeregRef();
	void SetDeregRef(DrawableManager::StorageListRef ref);
	void RegisterToScene();
	void DeregisterFromScene();

};

#endif