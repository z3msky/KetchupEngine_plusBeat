#include "AimReticle.h"

#include <Mouse.h>
#include <Mouse.h>
#include <VectApp.h>

#include "Ketchup.h"
#include "KMath.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ImageManager.h"
#include "ModelManager.h"
#include "CameraManager.h"
#include "TimeManager.h"

#include "Scene.h"
#include "SceneManager.h"
#include "KSprite.h"
#include "ScreenScale.h"
#include "Line.h"
#include "Plane.h"
#include "Tank.h"
#include "Visualizer.h"

AimReticle::AimReticle()
	: p_tank(nullptr)
{
	// create sprite
	p_crossHair = new KSprite(ImageManager::Get("reticle"));

	//p_crossHair->SetPivot(0, 0);
	p_crossHair->SetPixHeight(50);
	p_crossHair->SetPixWidth(50);
	//p_crossHair->SetRelHeight(2);
	//p_crossHair->SetRelWidth(1);
	m_rot = 0;

	// setup target
	m_transform.SetRotTrans(Matrix(TRANS, 0, 1, 0));
	m_transform.SetScale(Matrix(SCALE, 0.1f, 0.1f, 0.1f));
}

AimReticle::~AimReticle()
{
	delete p_crossHair;
}

void AimReticle::EnterScene()
{
	Updatable::SubmitRegistration();
	Drawable::SubmitRegistration();
}

void AimReticle::ExitScene()
{
	Updatable::SubmitDeregistration();
	Drawable::SubmitDeregistration();
}

void AimReticle::SetTank(Tank* tank)
{
	p_tank = tank;
}

void AimReticle::Update()
{
	// Line (Camera->Pointer)
	Camera* cam = SceneManager::GetCurrentScene()->GetMainCam();
	Line line;
	line.SetCameraToPointer(cam);

	// Plane (Tank plane)
	const Plane& plane = p_tank->GetFiringPlane();

	// Intersection
	Vect intersect;
	KMath::IntersectionPoint(plane, line, intersect);


	// Update target transform
	m_transform.SetRotTrans(Matrix(TRANS, intersect));

	float x, y;
	Mouse::GetCursor(x, y);
	//Trace::out("%f, %f\n", x, y);
	ScreenScale::ScaleMousePos(x, y);
	y = ScreenScale::GetOrigH() - y;
	p_crossHair->SetPos(x, y);

	// demo rotation
	m_rot += 2 * TimeManager::GetFrameTime();
	//p_crossHair->SetRot(m_rot);
}

void AimReticle::Draw2D()
{
	p_crossHair->Render();
}