#ifndef INPUTABLE_H
#define INPUTABLE_H

#include <AzulCore.h>
#include <map>

#include "RegistrationState.h"
#include "KeyListener.h"
#include "KeyEvent.h"

class InputRegistrationCommand;
class InputDeregistrationCommand;

class Inputable
{
public:

	struct RegistrationData
	{
		RegistrationState m_inRegState;
		InputRegistrationCommand* p_regCmd;
		InputDeregistrationCommand* p_deregCmd;
		KeyListener::StorageListRef m_deregRef;
	};

	using RegistrationID = std::pair<InputKey, KeyEvent>;
	using RegDataMap = std::map<RegistrationID, RegistrationData>;
	using RegDataMapPair = std::pair<RegistrationID, RegistrationData>;

	Inputable() {};
	Inputable(const Inputable&) = delete;
	Inputable& operator = (const Inputable&) = delete;
	virtual ~Inputable();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Callback for KeyPressed event on a keyboard key. To be overridden by the user. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="k">	The AZUL_KEY that triggered the callback. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void KeyPressed(AZUL_KEY k) { k; };

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Callback for KeyReleased event on a keyboard key. To be overridden by the user. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="k">	The AZUL_KEY that triggered the callback. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void KeyReleased(AZUL_KEY k) { k; };

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Callback for KeyPressed event on a mouse button. To be overridden by the user. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="m">	The AZUL_MOUSE that triggered the callback. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void KeyPressed(AZUL_MOUSE m) { m; };

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Callback for KeyReleased event on a mouse button. To be overridden by the user. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="m">	The AZUL_MOUSE that triggered the callback. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void KeyReleased(AZUL_MOUSE m) { m; };

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit input registration for the specified AZUL_KEY and KeyEvent to the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="k"> 	The AZUL_KEY to register for. </param>
	/// <param name="ev">	The KeyEvent to register for. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitRegistration(AZUL_KEY k, KeyEvent ev);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit input deregistration for the specified AZUL_KEY and KeyEvent from the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="k"> 	The AZUL_KEY to deregister from. </param>
	/// <param name="ev">	The KeyEvent to deregister from. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitDeregistration(AZUL_KEY k, KeyEvent ev);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit input registration for the specified AZUL_MOUSE and KeyEvent to the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="m"> 	An AZUL_MOUSE to register for. </param>
	/// <param name="ev">	The KeyEvent to register for. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitRegistration(AZUL_MOUSE m, KeyEvent ev);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Submit input deregistration for the specified AZUL_MOUSE and KeyEvent from the currently active Scene. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="m"> 	The AZUL_MOUSE to deregister from. </param>
	/// <param name="ev">	The KeyEvent to deregister from. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void SubmitDeregistration(AZUL_MOUSE m, KeyEvent ev);
	
	

private:

	RegDataMap m_regData;
	RegistrationData& GetRegData(InputKey k, KeyEvent ev);

	void privSubmitRegistration(InputKey k, KeyEvent ev);
	void privSubmitDeregistration(InputKey k, KeyEvent ev);

	// Attorney Access
	friend class InputableAttorney;

	void RegisterToScene(InputKey k, KeyEvent ev);
	void DeregisterFromScene(InputKey k, KeyEvent ev);

	KeyListener::StorageListRef GetDeregRef(InputKey k, KeyEvent ev);
	void SetDeregRef(InputKey k, KeyEvent ev, KeyListener::StorageListRef ref);

};

#endif