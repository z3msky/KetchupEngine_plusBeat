#include "Visualizer.h"

#include "ShaderManager.h"
#include "ModelManager.h"
#include "SceneManager.h"
#include "Colors.h"
#include "Scene.h"

#include "CollisionVolumeAttorney.h"
#include "BSphere.h"
#include "AABB.h"
#include "OBB.h"

#include "VisualizerCommand.h"
#include "ShowBSphereCommand.h"
#include "ShowAABBCommand.h"
#include "ShowOBBCommand.h"
#include "ShowPointCommand.h"
#include "ShowPipeCommand.h"
#include "VisualizerCommandFactory.h"

Visualizer* Visualizer::p_instance;
Vect Visualizer::m_defaultColor;

Visualizer::Visualizer()
{
	m_defaultColor = Colors::Blue;

	pGObj_unitSphere = new GraphicsObject_WireframeConstantColor(
		ModelManager::Get(ModelManager::unitSphereKey),
		ShaderManager::Get(ShaderManager::colorConstantKey),
		m_defaultColor
	);

	pGObj_unitBox = new GraphicsObject_WireframeConstantColor(
		ModelManager::Get(ModelManager::unitBoxKey),
		ShaderManager::Get(ShaderManager::colorConstantKey),
		m_defaultColor
	);
}

Visualizer::~Visualizer()
{
	delete pGObj_unitSphere;
	delete pGObj_unitBox;
}

Visualizer* Visualizer::Instance()
{
	if (!p_instance) p_instance = new Visualizer();
	return p_instance;
}

void Visualizer::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

void Visualizer::RenderAll()
{
	Visualizer* ins = Instance();
	
	VisualizerCommand* c;
	while (ins->m_commands.size())
	{
		c = ins->m_commands.front();
		c->Execute();
		ins->m_commands.pop_front();
	}
}

void Visualizer::ShowCollisionVolume(const CollisionVolume& vol, const Vect& col)
{
	CollisionVolumeAttorney::Visualize::DebugView(vol, col);
}

void Visualizer::ShowBSphere(const BSphere& bs, const Vect& col)
{
	Visualizer* ins = Instance();

	VisualizerCommand* c = ins->m_cmdFac.GetShowBSphere(bs, col);
	ins->m_commands.push_back(c);
}

void Visualizer::ShowAABB(const AABB& aabb, const Vect& col)
{
	Visualizer* ins = Instance();

	VisualizerCommand* c = ins->m_cmdFac.GetShowAABB(aabb.GetMin(), aabb.GetMax(), col);
	ins->m_commands.push_back(c);
}

void Visualizer::ShowAABB(const Vect& min, const Vect& max, const Vect& col)
{
	Visualizer* ins = Instance();

	VisualizerCommand* c = ins->m_cmdFac.GetShowAABB(min, max, col);
	ins->m_commands.push_back(c);
}

void Visualizer::ShowOBB(const OBB& obb, const Vect& col)
{
	Visualizer* ins = Instance();

	VisualizerCommand* c = ins->m_cmdFac.GetShowOBB(obb, col);
	ins->m_commands.push_back(c);
}

void Visualizer::ShowPoint(const Vect& pos, float rad, const Vect& col)
{
	Visualizer* ins = Instance();

	VisualizerCommand* c = ins->m_cmdFac.GetShowPoint(pos, rad, col);
	ins->m_commands.push_back(c);
}

void Visualizer::ShowPipe(const Vect& pos1, const Vect& pos2, float rad, const Vect& col)
{
	Visualizer* ins = Instance();

	VisualizerCommand* c = ins->m_cmdFac.GetShowPipe(pos1, pos2, rad, col);
	ins->m_commands.push_back(c);
}

void Visualizer::privRenderBSphere(const BSphere& s, const Vect& col)
{
	Visualizer* ins = Instance();

	float rad = s.GetRadius();
	Vect center = s.GetCenter();

	Matrix world = Matrix(SCALE, rad, rad, rad) * Matrix(TRANS, center);

	ins->pGObj_unitSphere->SetWorld(world);
	ins->pGObj_unitSphere->SetColor(col);

	ins->pGObj_unitSphere->Render(SceneManager::GetCurrentScene()->GetMainCam());
}

void Visualizer::privRenderAABB(const Vect& min, const Vect& max, const Vect& col)
{
	Visualizer* ins = Instance();

	float xScale = max.X() - min.X();
	float yScale = max.Y() - min.Y();
	float zScale = max.Z() - min.Z();
	Matrix scale(SCALE, xScale, yScale, zScale);

	float xTrans = 0.5f * (min.X() + max.X());
	float yTrans = 0.5f * (min.Y() + max.Y());
	float zTrans = 0.5f * (min.Z() + max.Z());
	Matrix trans(TRANS, Vect(xTrans, yTrans, zTrans));

	Matrix world = scale * trans;

	ins->pGObj_unitBox->SetWorld(world);
	ins->pGObj_unitBox->SetColor(col);

	ins->pGObj_unitBox->Render(SceneManager::GetCurrentScene()->GetMainCam());
}

void Visualizer::privRenderOBB(const OBB& obb, const Vect& col)
{
	Visualizer* ins = Instance();

	Vect min = obb.GetModelMin();
	Vect max = obb.GetModelMax();

	float scaleX = max.X() - min.X();
	float scaleY = max.Y() - min.Y();
	float scaleZ = max.Z() - min.Z();
	Matrix scale(SCALE, scaleX, scaleY, scaleZ);
	Matrix trans(TRANS, 0.5f * (max + min));
	
	Matrix world = scale * trans * obb.GetWorld();
	ins->pGObj_unitBox->SetWorld(world);
	ins->pGObj_unitBox->SetColor(col);

	ins->pGObj_unitBox->Render(SceneManager::GetCurrentScene()->GetMainCam());
}

void Visualizer::privRenderPoint(const Vect& pos, float rad, const Vect& col)
{
	Visualizer* ins = Instance();

	Matrix world = Matrix(SCALE, rad, rad, rad) * Matrix(TRANS, pos);

	ins->pGObj_unitSphere->SetWorld(world);
	ins->pGObj_unitSphere->SetColor(col);

	ins->pGObj_unitSphere->Render(SceneManager::GetCurrentScene()->GetMainCam());
}

void Visualizer::privRenderPipe(const Vect& pos1, const Vect& pos2, float rad, const Vect& col)
{
	Visualizer* ins = Instance();

	Vect between = pos2 - pos1;
	float dist = between.mag();
	Vect center = pos1 + (0.5f * between);

	Vect up(0, 1, 0);
	Vect fwd = between.getNorm();

	Matrix world = Matrix(SCALE, rad, rad, dist) * Matrix(RotOrientType::ROT_ORIENT, fwd, up) * Matrix(TRANS, center);

	ins->pGObj_unitBox->SetWorld(world);
	ins->pGObj_unitBox->SetColor(col);

	ins->pGObj_unitBox->Render(SceneManager::GetCurrentScene()->GetMainCam());
}
