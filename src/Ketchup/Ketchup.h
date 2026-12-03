#ifndef KETCHUP_H
#define KETCHUP_H

#include <string>
#include <AzulCore.h>

class EngineSettings;

class Ketchup: public Engine
{
public:
	
	static Ketchup* Instance();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Attaches user-defined EngineSettings class to the game. To be
	/// 			set in main before calling Run(). </summary>
	///
	/// <remarks>	Haru, 3/22/2023. </remarks>
	///
	/// <param name="settings">	A pointer to a class instance inheriting from EngineSettings. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void AttachSettings(EngineSettings* settings);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Runs the Ketchup Engine. </summary>
	///
	/// <remarks>	To be called in main </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void Run();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Returns the current window width. </summary>
	///
	/// <remarks>	Haru, 3/1/2023. </remarks>
	///
	/// <returns>	The window width. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static int GetWidth();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Returns the current window height. </summary>
	///
	/// <remarks>	Haru, 3/1/2023. </remarks>
	///
	/// <returns>	The window height. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static int GetHeight();

private:

	Ketchup();
	~Ketchup();
	static void Free();
	static Ketchup* p_instance;
	
	EngineSettings* p_settings;

	void Initialize();
	void LoadContent();
	void Update();
	void Draw();
	void UnLoadContent();

	void SetWindowName(const char* pWindowName);
	void SetWidthHeight(const int width, const int height);
	void SetVsync(bool enable);

	static float GetTimeInSeconds();

	// Attorney access
	friend class KetchupAttorney;

};

#endif