#ifndef ScreenScale_H
#define ScreenScale_H

class FreezeTime;

class ScreenScale
{
public:

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Scale mouse position from Mouse::GetPos() to adjust for screen scaling. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="x">	[in,out] The x coordinate. </param>
	/// <param name="y">	[in,out] The y coordinate. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void ScaleMousePos(float& x, float& y);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets original pixel height of the window. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <returns>	The original height. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static float GetOrigH();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets original pixel width of the window. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <returns>	The original width. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static float GetOrigW();

private:

	float m_origScreenH;
	float m_origScreenW;

	static ScreenScale* Instance();

	ScreenScale();
	ScreenScale(const ScreenScale&) = delete;
	ScreenScale& operator = (const ScreenScale&) = delete;
	~ScreenScale();
	static ScreenScale* p_instance;

	// Attorney Access
	friend class ScreenScaleAttorney;

	static void Init();
	static void Free();

};

#endif
