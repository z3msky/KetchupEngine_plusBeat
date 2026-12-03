#include"CameraManager.h"
#include"Ketchup.h"

CameraManager::CameraManager()
	: p_mainCam(nullptr), p_defaultCam(nullptr)
{
	// create main camera
	p_defaultCam = new Camera(Camera::Type::PERSPECTIVE_3D);
	p_defaultCam->setViewport(0, 0, Ketchup::GetWidth(), Ketchup::GetHeight());
	p_defaultCam->setPerspective(35.0f, float(Ketchup::GetWidth()) / float(Ketchup::GetHeight()), 1.0f, 5000.0f);
	p_mainCam = p_defaultCam;

	// orient main camera
	Vect up3DCam(0.0f, 1.0f, 0.0f);
	Vect pos3DCam(50.0f, 50.0f, 150.0f);
	Vect lookAt3DCam(0.0f, 0.0f, 0.0f);
	p_defaultCam->setOrientAndPosition(up3DCam, lookAt3DCam, pos3DCam);
	p_defaultCam->updateCamera();

	// create UI camera
	p_uiCam = new Camera(Camera::Type::ORTHOGRAPHIC_2D);
	p_uiCam->setViewport(0, 0, Ketchup::GetWidth(), Ketchup::GetHeight());
	p_uiCam->setOrthographic(-0.5f * Ketchup::GetWidth(), +0.5f * Ketchup::GetWidth(), 
		-0.5f * Ketchup::GetHeight(), +0.5f * Ketchup::GetHeight(),
		1.0f, 1000.0f);

	// orient UI camera
	Vect up2D(0, 1, 0);
	Vect look2D(0, 0, -1);
	Vect pos2D(0, 0, 0);
	p_uiCam->setOrientAndPosition(up2D, look2D, pos2D);
	p_uiCam->updateCamera();

}

CameraManager::~CameraManager()
{
	delete p_defaultCam;
	delete p_uiCam;
}

Camera* CameraManager::GetMainCam()
{
	return p_mainCam;
}

Camera* CameraManager::GetUICam()
{
	return p_uiCam;
}