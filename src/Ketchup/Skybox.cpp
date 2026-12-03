#include "Skybox.h"

#include <GpuVertTypes.h>

#include "SceneManager.h"
#include "Scene.h"

#include "ModelManager.h"
#include "TextureManager.h"
#include "ShaderManager.h"

Skybox::Skybox(Texture* tex, float len)
{
	p_target = this;
	p_model = BuildModel(len);

	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);

	pGObj_Skybox = new GraphicsObject_TextureFlat(
		p_model, ShaderManager::Get("textureFlat"), tex);

	m_transform.SetRotTrans(Matrix(IDENTITY));

	Matrix world = m_transform.GetWorld();
	pGObj_Skybox->SetWorld(world);

}

Skybox::~Skybox()
{
	delete p_model;
	delete pGObj_Skybox;
}

inline float U(float n)
{
	return n / 4.0f;
}

inline float V(float n)
{
	return n / 3.0f;
}

Model* Skybox::BuildModel(float len)
{
	int nverts = 14;
	VertexStride_VUN* pVerts = new VertexStride_VUN[nverts];

	int ntri = 12;
	TriangleIndex* pTriList = new TriangleIndex[ntri];

	//////////////////////// VERTS //////////
	

	// FRONT
	pVerts[0].set(-0.5f * len, +0.5f * len, -0.5f * len, U(3), V(1), 0, 0, 1);
	pVerts[1].set(+0.5f * len, +0.5f * len, -0.5f * len, U(4), V(1), 0, 0, 1);
	pVerts[2].set(-0.5f * len, -0.5f * len, -0.5f * len, U(3), V(2), 0, 0, 1);
	pVerts[3].set(+0.5f * len, -0.5f * len, -0.5f * len, U(4), V(2), 0, 0, 1);

	// RIGHT
	pVerts[4].set(-0.5f * len, +0.5f * len, +0.5f * len, U(2), V(1), 0, 0, 1);
	pVerts[5].set(-0.5f * len, -0.5f * len, +0.5f * len, U(2), V(2), 0, 0, 1);

	// BACK
	pVerts[6].set(+0.5f * len, +0.5f * len, +0.5f * len, U(1), V(1), 0, 0, 1);
	pVerts[7].set(+0.5f * len, -0.5f * len, +0.5f * len, U(1), V(2), 0, 0, 1);

	// LEFT
	pVerts[8].set(+0.5f * len, +0.5f * len, -0.5f * len, U(0), V(1), 0, 0, 1);
	pVerts[9].set(+0.5f * len, -0.5f * len, -0.5f * len, U(0), V(2), 0, 0, 1);

	// TOP
	pVerts[10].set(+0.5f * len, +0.5f * len, -0.5f * len, U(1), V(0), 0, 0, 1);
	pVerts[11].set(-0.5f * len, +0.5f * len, -0.5f * len, U(2), V(0), 0, 0, 1);

	// BOTTOM
	pVerts[12].set(+0.5f * len, -0.5f * len, -0.5f * len, U(1), V(3), 0, 0, 1);
	pVerts[13].set(-0.5f * len, -0.5f * len, -0.5f * len, U(2), V(3), 0, 0, 1);



	//////////////////////// TRIS  //////////
	// 
	// FRONT
	pTriList[0].set(0, 2, 1);
	pTriList[1].set(2, 3, 1);

	// RIGHT
	pTriList[2].set(4, 5, 0);
	pTriList[3].set(5, 2, 0);

	// BACK
	pTriList[4].set(4, 6, 5);
	pTriList[5].set(5, 6, 7);

	// LEFT
	pTriList[6].set(7, 6, 8);
	pTriList[7].set(8, 9, 7);

	// TOP
	pTriList[8].set(10, 6, 4);
	pTriList[9].set(4, 11, 10);

	// BOTTOM
	pTriList[10].set(5, 7, 12);
	pTriList[11].set(5, 12, 13);

	Model* model = new Model(pVerts, nverts, pTriList, ntri);

	delete[] pVerts;
	delete[] pTriList;

	return model;
}

void Skybox::CenterAround(Entity* target)
{
	p_target = target;
}

void Skybox::FreezePosition()
{
	p_target = this;
}

void Skybox::EnterScene()
{
	Updatable::SubmitRegistration();
	Drawable::SubmitRegistration();
}

void Skybox::ExitScene()
{
	Updatable::SubmitDeregistration();
	Drawable::SubmitDeregistration();
}

void Skybox::Update()
{
	Vect pos = p_target->GetTransform().GetPos();
	Matrix trans = Matrix(ROT_Y, 2) * Matrix(TRANS, pos);

	m_transform.SetRotTrans(trans);
	Matrix world = m_transform.GetWorld();
	pGObj_Skybox->SetWorld(world);
}

void Skybox::Draw()
{
	pGObj_Skybox->Render(SceneManager::GetCurrentScene()->GetMainCam());
}