#include "Wall.h"

#include <GpuVertTypes.h>

#include "SceneManager.h"
#include "Scene.h"

#include "ModelManager.h"
#include "TextureManager.h"
#include "ShaderManager.h"

Wall::Wall(Texture* tex, const Vect& p1, const Vect& p2, float height, float thickness)
	: m_len((p2 - p1).mag()), m_thick(thickness), m_height(height)
{
	p_model = BuildModel();

	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);

	pGObj_Wall = new GraphicsObject_TextureFlat(
		p_model, ShaderManager::Get("textureFlat"), tex);

	Vect p1to2 = p2 - p1;
	Vect mid = p1 + (0.5f * p1to2);

	Vect left = p1to2.getNorm();
	Vect up(0, 1, 0);
	Vect fwd = left.cross(up);
	up = fwd.cross(left);

	m_transform.SetRotTrans(Matrix(ROT_ORIENT, fwd, up) * Matrix(TRANS, mid));

	Matrix world = m_transform.GetWorld();
	pGObj_Wall->SetWorld(world);

	SetColliderModel(pGObj_Wall->getModel(), Collidable::VOLUME_TYPE::OBB);

}

Wall::~Wall()
{
	delete p_model;
	delete pGObj_Wall;
}

Model* Wall::BuildModel()
{
	int nverts = 24;
	VertexStride_VUN* pVerts = new VertexStride_VUN[nverts];

	int ntri = 12;
	TriangleIndex* pTriList = new TriangleIndex[ntri];

	// needed values
	float halflen = m_len / 2.0f;
	float halfthick = m_thick / 2.0f;

	// Front
	pVerts[0].set(+halflen, m_height, -halfthick, 0, 0, 0, 0 , 1);
	pVerts[1].set(+halflen, 0, -halfthick, 0, 0, 0, 0 , 1);
	pVerts[2].set(-halflen, 0, -halfthick, 0, 0, 0, 0 , 1);
	pVerts[3].set(-halflen, m_height, -halfthick, 0, 0, 0, 0 , 1);

	pTriList[0].set(0, 1, 2);
	pTriList[1].set(0, 2, 3);

	// Back
	pVerts[4].set(+halflen, m_height, +halfthick, 0, 0, 0, 0, 1);
	pVerts[5].set(+halflen, 0, +halfthick, 0, 0, 0, 0, 1);
	pVerts[6].set(-halflen, 0, +halfthick, 0, 0, 0, 0, 1);
	pVerts[7].set(-halflen, m_height, +halfthick, 0, 0, 0, 0, 1);

	pTriList[2].set(4, 6, 5);
	pTriList[3].set(4, 7, 6);

	// Left
	pVerts[8].set(+halflen, m_height, +halfthick, 0, 0, 1, 0, 0);
	pVerts[9].set(+halflen, 0, +halfthick, 0, 0, 1, 0, 0);
	pVerts[10].set(+halflen, 0, -halfthick, 0, 0, 1, 0, 0);
	pVerts[11].set(+halflen, m_height, -halfthick, 0, 0, 1, 0, 0);

	pTriList[4].set(8, 9, 10);
	pTriList[5].set(8, 10, 11);

	// Right
	pVerts[12].set(-halflen, m_height, +halfthick, 0, 0, -1, 0, 0);
	pVerts[13].set(-halflen, 0, +halfthick, 0, 0, -1, 0, 0);
	pVerts[14].set(-halflen, 0, -halfthick, 0, 0, -1, 0, 0);
	pVerts[15].set(-halflen, m_height, -halfthick, 0, 0, -1, 0, 0);
	
	pTriList[6].set(12, 14, 13);
	pTriList[7].set(12, 15, 14);

	// Top
	pVerts[16].set(+halflen, m_height, +halfthick, 0, 0, 0, 1, 0);
	pVerts[17].set(+halflen, m_height, -halfthick, 0, 0, 0, 1, 0);
	pVerts[18].set(-halflen, m_height, -halfthick, 0, 0, 0, 1, 0);
	pVerts[19].set(-halflen, m_height, +halfthick, 0, 0, 0, 1, 0);

	pTriList[8].set(16, 17, 18);
	pTriList[9].set(16, 18, 19);

	// Bottom
	pVerts[20].set(+halflen, 0, +halfthick, 0, 0, 0, -1, 0);
	pVerts[21].set(+halflen, 0, -halfthick, 0, 0, 0, -1, 0);
	pVerts[22].set(-halflen, 0, -halfthick, 0, 0, 0, -1, 0);
	pVerts[23].set(-halflen, 0, +halfthick, 0, 0, 0, -1, 0);

	pTriList[10].set(20, 22, 21);
	pTriList[11].set(20, 23, 22);
	

	Model* model = new Model(pVerts, nverts, pTriList, ntri);

	delete[] pVerts;
	delete[] pTriList;

	return model;
}

void Wall::EnterScene()
{
	Drawable::SubmitRegistration();

	Collidable::SetCollidableGroup<Wall>();
	Collidable::SubmitRegistration();
	Matrix world = m_transform.GetWorld();
	pGObj_Wall->SetWorld(world);
	UpdateCollisionData(world);
}

void Wall::ExitScene()
{
	Drawable::SubmitDeregistration();
	Collidable::SubmitDeregistration();
}

void Wall::Draw()
{
	pGObj_Wall->Render(SceneManager::GetCurrentScene()->GetMainCam());
}