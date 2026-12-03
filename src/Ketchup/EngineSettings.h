#ifndef EngineSettings_H
#define EngineSettings_H

class Ketchup;

class EngineSettings
{
public:
	EngineSettings();
	EngineSettings(const EngineSettings&) = delete;
	EngineSettings& operator = (const EngineSettings&) = delete;
	virtual ~EngineSettings() = default;

protected:

	void SetWindowName(const char* pWindowName);
	void SetWidthHeight(const int width, const int height);
	void SetVsync(bool enable);
	void SetClearColor(float red, float green, float blue, float alpha);

private:

	friend class EngineSettingsAttorney;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Loads the resources necessary for the game. Called automatically by Ketchup when
	/// 			Run() is called, after InitGame().
	/// 			To be overridden by user. </summary>
	///
	/// <remarks>	Haru, 3/22/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void LoadResources() {};
	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Initializes the game. Called automatically by Ketchup when
	/// 			Run() is called. 
	/// 			To be overridden by user.</summary>
	///
	/// <remarks>	Haru, 3/22/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void InitGame() {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Cleans up the game after running. Called automatically by Ketchup 
	/// 			at the end of the game.
	/// 			To be overridden by user.  </summary>
	///
	/// <remarks>	Haru, 3/22/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void EndGame() {};

	void Attach(Ketchup* k);

	Ketchup* p_ketchup;

};

#endif 
