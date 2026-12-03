#ifndef TIMEMANAGER_H
#define TIMEMANAGER_H

class FreezeTime;

class TimeManager
{
public:

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the total in-game runtime in seconds. </summary>
	///
	/// <remarks>	Haru, 3/12/2023. </remarks>
	///
	/// <returns>	The time. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static float GetTime();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the in-game time passed between the start of the last frame and
	/// 			the start of the current frame.</summary>
	///
	/// <remarks>	Haru, 3/12/2023. </remarks>
	///
	/// <returns>	The frame time. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static float GetFrameTime();

private:

	static TimeManager* Instance();

	TimeManager();
	TimeManager(const TimeManager&) = delete;
	TimeManager& operator = (const TimeManager&) = delete;
	~TimeManager();


	float m_prevTime;
	float m_currTime;
	float m_frameTime;

	static FreezeTime* p_freezeTime;
	static TimeManager* p_instance;

	// Attorney Access
	friend class TimeManagerAttorney;
	static float UpdateTime();
	static void Free();

};

#endif
