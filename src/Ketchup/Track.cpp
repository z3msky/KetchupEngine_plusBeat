#include "Track.h"

#include <GpuVertTypes.h>

#include "Visualizer.h"
#include "Colors.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "TrackBuilder.h"

Track::Track()
	:p_mesh(nullptr), p_gObj(nullptr)
{
	SubmitSceneEntry();
}

Track::~Track()
{
	if (p_mesh) delete p_mesh;
	if (p_gObj) delete p_gObj;
}

void Track::BuildTrack(TrackID id)
{
	TrackBuilder::BuildTrack(this, id);
}

void Track::push_back(Vect pos)
{
	TrackPoint point;
	point.center = pos;

	m_data.push_back(point);

	privCalcTrackEdges();
}

void Track::privCalcTrackEdges()
{
	privCalcDirection();
	privCalcAngle();

	for (auto i = m_data.begin(); i != m_data.end(); i++)
	{
		// find vector perp to up and direction
		Vect up(0, 1, 0);
		Vect left = up.cross(i->direction);
		left.norm();

		i->left = i->center + (left * (m_width / 2.0f));
		i->right = i->center + (left * (-m_width / 2.0f));
	}
}

void Track::privCalcAngle()
{
	m_data.begin()->angle = 0;
	(m_data.end() - 1)->angle = 0;

	if (m_data.size() >= 3)
	{
		auto prev = m_data.begin();
		auto curr = prev + 1;
		auto next = curr + 1;

		while (next != m_data.end())
		{
			Vect prevToCurr = curr->center - prev->center;
			Vect currToNext = next->center - curr->center;

			// > 0 turns left, < 0 turns right
			float dot = currToNext.dot(prevToCurr);
			curr->angle = dot;

			prev = curr;
			curr = next;
			next = curr + 1;
		}
	}
}

void Track::privCalcDirection()
{
	for (auto i = m_data.begin(); i + 1 != m_data.end(); i++)
	{
		i->direction = (i + 1)->center - i->center;
	}

	if (m_data.size() > 1) (m_data.end()-1)->direction = Vect((m_data.end() - 2)->direction);
}

void Track::GenerateMesh()
{

	if (p_mesh) delete p_mesh;
	if (p_gObj) delete p_gObj;

	int nverts = m_data.size() * 2;
	VertexStride_VUN* pVerts = new VertexStride_VUN[nverts];


	int numSquares = m_data.size() - 1;
	int ntri = numSquares * 2;
	TriangleIndex* pTriList = new TriangleIndex[ntri];

	int vert = 0;
	for (auto i = m_data.begin(); i != m_data.end(); i++)
	{
		auto next = i + 1;
		pVerts[vert].set(i->left.X(), i->left.Y(), i->left.Z(), 0, 0, 0, 1, 0);
		pVerts[vert + 1].set(i->right.X(), i->right.Y(), i->right.Z(), 0, 0, 0, 1, 0);
		vert += 2;
	}

	vert = 0;
	int tri = 0;
	for (auto i = m_data.begin(); i + 1 != m_data.end(); i++)
	{
		pTriList[tri].set(vert, vert + 3, vert + 2);
		pTriList[tri + 1].set(vert + 1, vert + 3, vert);
		vert += 2;
		tri += 2;
	}


	p_mesh = new Model(pVerts, nverts, pTriList, ntri);


	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);
	p_gObj = new GraphicsObject_TextureLight(
		p_mesh,
		ShaderManager::Get("textureLight"),
		TextureManager::Get("red"),
		LightColor,
		LightPos
	);

	delete[] pVerts;
	delete[] pTriList;
}

void Track::EnterScene()
{
	Updatable::SubmitRegistration();
	Drawable::SubmitRegistration();
}

void Track::ExitScene()
{
	Updatable::SubmitDeregistration();
	Drawable::SubmitDeregistration();
}

void Track::Update()
{
	for each (TrackPoint p in m_data)
	{
		Visualizer::ShowPoint(p.center, 2, Colors::Pink);
		Visualizer::ShowPoint(p.left, 2, Colors::Yellow);
		Visualizer::ShowPoint(p.right, 2, Colors::Yellow);
	}
}

void Track::Draw()
{
	assert(p_mesh && p_gObj && "Need mesh for track");
	p_gObj->Render(SceneManager::GetCurrentScene()->GetMainCam());
}