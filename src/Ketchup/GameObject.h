#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "Updatable.h"
#include "Drawable.h"
#include "Inputable.h"
#include "Collidable.h"

class GameObjectRegistrationCommand;
class GameObjectDeregistrationCommand;

class GameObject : public Updatable, public Drawable, public Inputable, public Collidable
{
public:

	GameObject();
	GameObject(const GameObject&) = delete;
	GameObject& operator = (const GameObject&) = delete;
	virtual ~GameObject();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Processes necessary for entering the Scene. Users should override as necessary
	/// 			and put X-able registration calls here, as well as any additional setup that is 
	/// 			done per-entry. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void EnterScene() {};


	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Processes necessary for exiting the Scene. Users should override as necessary
	/// 			and put X-able deregistration calls here, as well as any additional cleanup that is 
	/// 			done per-exit. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void ExitScene() {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit scene entry to the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitSceneEntry();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit scene exit to the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitSceneExit();

private:

	// info for scene exit/entry
	RegistrationState m_regState;
	GameObjectRegistrationCommand* p_regCmd;
	GameObjectDeregistrationCommand* p_deregCmd;

	friend class GameObjectAttorney;
	void privEnterScene();
	void privExitScene();

};

#endif