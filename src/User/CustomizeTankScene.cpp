#include "CustomizeTankScene.h"

#include "Tank.h"
#include "CameraController.h"
#include "LookAtCameraBehavior.h"
#include "RotateTankController.h"
#include "TankCustomizer.h"

#include "BasicBulletFactory.h"
#include "RocketFactory.h"
#include "ScreenShaker.h"
#include "ScreenLog.h"

CustomizeTankScene::CustomizeTankScene()
	: p_camController(nullptr)
{

}

void CustomizeTankScene::Init()
{
	ScreenLog::ConnectToScene();

	p_tank = new Tank();
	p_tankController = new RotateTankController();
	p_tank->AttachController(p_tankController);

	p_camController = new CameraController();
	p_camBehavior = new LookAtCameraBehavior(p_camController, p_tank, Vect(0, 60, -70));
	p_camController->AddBehavior(p_camBehavior);

	p_tankCustomizer = new TankCustomizer(p_tank);
	p_tankCustomizer->SetPos(50, 400);
}

void CustomizeTankScene::End()
{
	ScreenLog::DisconnectFromScene();

	delete p_tank;
	delete p_tankController;
	delete p_camController;
	delete p_camBehavior;

	delete p_tankCustomizer;

	BasicBulletFactory::Free();
	RocketFactory::Free();
	ScreenShaker::Free();

}