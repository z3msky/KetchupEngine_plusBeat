#ifndef CAMERAMANAGER_H
#define CAMERAMANAGER_H

#include <Camera.h>

class CameraManager
{
public:

	CameraManager();
	CameraManager(const CameraManager&) = delete;
	CameraManager& operator = (const CameraManager&) = delete;
	~CameraManager();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the main 3D perspective camera. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <returns>	A pointer to the main camera. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	Camera* GetMainCam();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the orthographic UI camera for KSprite based rendering. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <returns>	A pointer to the UI camera. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	Camera* GetUICam();

private:

	Camera* p_mainCam;
	Camera* p_uiCam;

	Camera* p_defaultCam;
};

#endif