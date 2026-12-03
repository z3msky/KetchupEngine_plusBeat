#include "Terrain.h"

#include "ShaderManager.h"
#include "Texture.h"
#include "SceneManager.h"
#include "Scene.h"
#include "KMath.h"
#include "Visualizer.h"
#include "BSphere.h"
#include "TerrainRect.h"
#include "TerrainIteratorAttorney.h"
#include "AABB.h"
#include "Colors.h"
#include "Line.h"

#include <TextureTGA.h>
#include <GPUVertTypes.h>

Terrain::Terrain(const char* hmPath, Texture* tex, float len, float maxheight, float ytrans, int RepeatU, int RepeatV)
	: m_pixelWidth(0), m_y(ytrans), m_side(0), m_sideLen(len), m_cellSideLen(0), p_model(nullptr), pGObj_terrainLight(nullptr)
{
	// create graphics object
	Vect LightColor(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos(1.0f, 1.0f, 1.0f, 1.0f);
	BuildTerrainModel(hmPath, len, maxheight, ytrans, RepeatU, RepeatV);

	pGObj_terrainLight = new GraphicsObject_TextureLight(
		p_model,
		ShaderManager::Get("textureLight"),
		tex,
		LightColor,
		LightPos
	);

	Vect wireColor = Colors::Aquamarine;
	pGObj_WF = new GraphicsObject_WireframeConstantColor(
		p_model,
		ShaderManager::Get(ShaderManager::colorConstantKey),
		wireColor
	);

	p_nullAABB = new AABB(Vect(0, -1000000, 0), Vect(0, -1000000, 0));
}

Terrain::~Terrain()
{
	if (p_model) delete p_model;
	if (pGObj_terrainLight) delete pGObj_terrainLight;
	if (pGObj_WF) delete pGObj_WF;
	if (m_aabbs)
	{
		for (int i = 0; i < m_cellCount; i++) delete m_aabbs[i];
		delete[] m_aabbs;
	}
	delete p_nullAABB;

	delete p_begin;
	delete p_end;
	delete p_defaultRect;

	if (m_vertNormals) delete[] m_vertNormals;
}

float Terrain::GetSideLength()
{
	return m_sideLen;
}

float Terrain::GetMinHeight()
{
	return m_y;
}

void Terrain::DrawTerrain()
{
	pGObj_terrainLight->Render(SceneManager::GetCurrentScene()->GetMainCam());
	//pGObj_WF->Render(SceneManager::GetCurrentScene()->GetMainCam());
}

TerrainIterator Terrain::CellFromPos(const Vect& pos) const
{

	float adjX = -pos.X() + (m_sideLen/2);
	float adjZ = -pos.Z() + (m_sideLen/2);

	int cellI = (int) ((adjX / m_cellSideLen));
	int cellJ = (int) ((adjZ / m_cellSideLen));
	
	return TerrainIterator(cellI, cellJ, p_defaultRect);
}

TerrainRect Terrain::CellsUnderBSphere(const BSphere& bs) const
{
	Vect offset(bs.GetRadius(), 0, bs.GetRadius());
	Vect maxP = bs.GetCenter() - offset;
	Vect minP = bs.GetCenter() + offset;

	//Visualizer::ShowPipe(bs.GetCenter(), bs.GetCenter() + Vect(0, -10, 0), 0.01f);

	TerrainIterator minIter = CellFromPos(minP);
	TerrainIterator maxIter = CellFromPos(maxP);

	return TerrainRect(minIter, maxIter);
}

void Terrain::PosOnTerrain(Vect& pos, Vect& posOut, Vect& normOut)
{
	Line line(pos, Vect(0, -1, 0));
	line.Show();

	// Isolate cell
	TerrainIterator cell = CellFromPos(pos);
	if (cell.IsOutOfBounds() || cell.IsBorder())
	{
		posOut = pos;
		normOut = Vect(0, 1, 0);
		return;
	}

	Vect* verts = p_model->getVectList();
	TriangleIndex* tris = p_model->getTriangleList();

	int cellIndex = TerrainIteratorAttorney::Get::I(&cell) * (m_side - 1) + TerrainIteratorAttorney::Get::J(&cell);
	int t1Index = cellIndex * 2;
	int t2Index = t1Index + 1;

	TriangleIndex t1 = tris[t1Index];
	TriangleIndex t2 = tris[t2Index];

	assert(t1.v1 == t2.v1);
	assert(t1.v2 == t2.v0);

	// 4 points which make up the two tris
	//Vect A = verts[t1.v1];
	//Vect C = verts[t2.v0];
	//Vect B1 = verts[t1.v0];
	//Vect B2 = verts[t2.v2];
	
	Vect A, B, C;
	Vect aNorm, bNorm, cNorm;
	Vect referencePoint = verts[t1.v1];
	float beta, gamma;

	// Upper or lower tri
	Vect v = pos - referencePoint;
	if (v.X() > v.Z())
	{
		A = verts[t2.v0];
		B = verts[t2.v2];
		C = verts[t1.v1];

		aNorm = m_vertNormals[t2.v0];
		bNorm = m_vertNormals[t2.v2];
		cNorm = m_vertNormals[t1.v1];

		beta = ((pos - A)).X() / m_cellSideLen;
		gamma = ((pos - A)).Z() / m_cellSideLen;
	}
	else
	{
		A = verts[t1.v1];
		B = verts[t1.v0];
		C = verts[t2.v0];

		aNorm = m_vertNormals[t1.v1];
		bNorm = m_vertNormals[t1.v0];
		cNorm = m_vertNormals[t2.v0];

		beta = (-(pos - A)).X() / m_cellSideLen;
		gamma = (-(pos - A)).Z() / m_cellSideLen;
	}

	// Show proper tri
	//Visualizer::ShowPoint(A, 0.05f, Colors::Red);
	//Visualizer::ShowPoint(B, 0.05f, Colors::Green);
	//Visualizer::ShowPoint(C, 0.05f, Colors::Blue);
	//Visualizer::ShowPipe(A, A + (0.5f * aNorm), 0.01f, Colors::Red);
	//Visualizer::ShowPipe(B, B + (0.5f * bNorm), 0.01f, Colors::Green);
	//Visualizer::ShowPipe(C, C + (0.5f * cNorm), 0.01f, Colors::Blue);


	// interp visual
	Vect vecfromA = beta * (B - A);
	Vect midpoint = A + vecfromA;
	Vect vecFromMid = gamma * (C - B);
	Vect finPoint = midpoint + vecFromMid;
	//Visualizer::ShowPipe(A, midpoint, 0.01f, Colors::Pink);
	//Visualizer::ShowPipe(midpoint, finPoint, 0.01f, Colors::Pink);

	// Calculate Y
	float posY = A.Y() + (beta * (B.Y() - A.Y())) + (gamma * (C.Y() - B.Y()));
	posOut = Vect(pos.X(), posY, pos.Z());
	//Visualizer::ShowPoint(posOut, 0.05f, Colors::Purple);


	// Calculate normal
	normOut = aNorm + (beta * (bNorm - aNorm)) + (gamma * (cNorm - bNorm));
	//Visualizer::ShowPipe(posOut, posOut + (0.5f * normOut), 0.01f, Colors::Purple);
}

void Terrain::BuildTerrainModel(std::string heightmapFile, float len, float maxheight, float ytrans, int RepeatU, int RepeatV)
{
	int imgW, imgH, icomp;
	unsigned int dtype;
	std::string path = "../Assets/Terrain/" + heightmapFile;

	GLbyte* imgData = gltReadTGABits(path.c_str(), &imgW, &imgH, &icomp, &dtype);
	assert(imgW == imgH && "Terrain HM not square");

	m_side = imgW;		// the image should be square
	m_pixelWidth = 3;	// 3 bytes RGB per pixel


	// ** much work to add below **
	int nverts = m_side * m_side;
	VertexStride_VUN* pVerts = new VertexStride_VUN[nverts];

	int ntri = 2 * (m_side - 1) * (m_side - 1);
	TriangleIndex* pTriList = new TriangleIndex[ntri];

	float halflen = len / 2;
	float inc = len / (float)(m_side - 1);
	float u = 0;
	float v = 1;
	float uinc = (float)RepeatU / (float)m_side;
	float vinc = (float)RepeatV / (float)m_side;

	float x = halflen;
	float y = 0.0f;
	float z = halflen;
	uint8_t h_val;
	for (unsigned int i = 0; i < m_side; i++)
	{
		v = 1;
		for (unsigned int j = 0; j < m_side; j++)
		{
			h_val = imgData[TexelIndex(i, j)];
			y = (float)h_val / 255.0f * maxheight + ytrans;

			pVerts[j * m_side + i].set(x, y, z, u, v, 0, 1, 0);
			z -= inc;
			v -= vinc;
		}
		u += uinc;
		x -= inc;
		z = halflen;
	}

	m_cellCount = (m_side - 1) * (m_side - 1);

	p_begin = new TerrainIterator(0, 0, nullptr);
	p_end = new TerrainIterator(m_side - 1, m_side - 1, nullptr);
	p_defaultRect = new TerrainRect(*p_begin, *p_end);

	m_aabbs = new AABB*[m_cellCount];
	m_cellSideLen = len / (float)(m_side - 1);
	int tri = 0;
	Vect points[4];
	Vect min;
	Vect max;
	for (unsigned int i = 0; i < m_side - 1; i++)
	{
		for (unsigned int j = 0; j < m_side - 1; j++)
		{
			int v0 = j * m_side + i;
			int v1 = v0 + 1;
			int v2 = v0 + m_side;
			int v3 = v0 + m_side + 1;

			pTriList[tri].set(v1, v0, v3);
			tri++;
			pTriList[tri].set(v3, v0, v2);
			tri++;

			// Cell AABB info
			points[0] = Vect(pVerts[v0].x, pVerts[v0].y, pVerts[v0].z);
			points[1] = Vect(pVerts[v1].x, pVerts[v1].y, pVerts[v1].z);
			points[2] = Vect(pVerts[v2].x, pVerts[v2].y, pVerts[v2].z);
			points[3] = Vect(pVerts[v3].x, pVerts[v3].y, pVerts[v3].z);
			KMath::MinMaxPoints(min, max, points, 4);

			m_aabbs[j * (m_side - 1) + i] = new AABB(min, max);
		}
	}

	// calc normals
	int vert;
	Vect n(0, 0, 0);
	Vect p0;
	Vect p1;
	Vect v0;
	Vect v1;
	m_vertNormals = new Vect[nverts];

	for (unsigned int i = 0; i < m_side; i++)
	{
		for (unsigned int j = 0; j < m_side; j++)
		{
			vert = j * m_side + i;

			if (i == 0 || j == 0 || i == m_side - 1 || j == m_side - 1)
			{
				n = Vect(0, 1, 0);
			}
			else
			{
				// incident tri 1
				p0 = Vect(pVerts[vert + m_side].x, pVerts[vert + m_side].y, pVerts[vert + m_side].z);
				p1 = Vect(pVerts[vert - 1].x, pVerts[vert - 1].y, pVerts[vert - 1].z);
				n += p1.cross(p0);

				// incident tri 2
				p0 = Vect(pVerts[vert - 1].x, pVerts[vert - 1].y, pVerts[vert - 1].z);
				p1 = Vect(pVerts[vert - m_side - 1].x, pVerts[vert - m_side - 1].y, pVerts[vert - m_side - 1].z);
				n += p1.cross(p0);

				// incident tri 3
				p0 = Vect(pVerts[vert - m_side - 1].x, pVerts[vert - m_side - 1].y, pVerts[vert - m_side - 1].z);
				p1 = Vect(pVerts[vert - m_side].x, pVerts[vert - m_side].y, pVerts[vert - m_side].z);
				n += p1.cross(p0);

				// incident tri 4
				p0 = Vect(pVerts[vert - m_side].x, pVerts[vert - m_side].y, pVerts[vert - m_side].z);
				p1 = Vect(pVerts[vert + 1].x, pVerts[vert + 1].y, pVerts[vert + 1].z);
				n += p1.cross(p0);

				// incident tri 5
				p0 = Vect(pVerts[vert + 1].x, pVerts[vert + 1].y, pVerts[vert + 1].z);
				p1 = Vect(pVerts[vert + m_side + 1].x, pVerts[vert + m_side + 1].y, pVerts[vert + m_side + 1].z);
				n += p1.cross(p0);

				// incident tri 6
				p0 = Vect(pVerts[vert + m_side + 1].x, pVerts[vert + m_side + 1].y, pVerts[vert + m_side + 1].z);
				p1 = Vect(pVerts[vert + m_side].x, pVerts[vert + m_side].y, pVerts[vert + m_side].z);
				n += p1.cross(p0);

				n.norm();
			}

			pVerts[vert].nx = n.X();
			pVerts[vert].ny = n.Y();
			pVerts[vert].nz = n.Z();
			m_vertNormals[vert] = n;
		}
	}

	p_model = new Model(pVerts, nverts, pTriList, ntri);

	delete[] pVerts;
	delete[] pTriList;
}

const AABB& Terrain::GetCellAABB(int i, int j) const
{
	int index = j * (m_side - 1) + i;
	if (index < 0 || index >= m_cellCount) return *p_nullAABB;
	return *m_aabbs[index];
}

int Terrain::TexelIndex(int x, int y)
{
	return m_pixelWidth * (y * m_side + x);
}