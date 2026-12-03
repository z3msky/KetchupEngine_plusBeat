#ifndef ScreenLog_H
#define ScreenLog_H

#include <AzulCore.h>
#include <string>

#include "GameObject.h"

class SpriteString;

class ScreenLog : public GameObject
{
public:

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Connects ScreenLog to the active scene. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void ConnectToScene();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Disconnects ScreenLog from the active scene. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void DisconnectFromScene();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Writes a message to the ScreenLog. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="message">	The message. </param>
	/// <param name="...">	  	Variable arguments providing additional information. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void Write(const char* message, ...);
	
	void Draw2D() override;


private:

	static ScreenLog* Instance();

	void EnterScene() override;
	void ExitScene() override;

	ScreenLog();
	ScreenLog(const ScreenLog&) = delete;
	ScreenLog& operator= (const ScreenLog&) = delete;
	~ScreenLog();

	static char debugBuf[256];
	std::string m_text;
	SpriteString* p_textDisplay;

	static ScreenLog* p_instance;

	// Attorney Access
	friend class ScreenLogAttorney;

	static void Free();
	static void Clear();
	static void UpdateTextDisplay();

};

#endif