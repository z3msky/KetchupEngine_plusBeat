#ifndef _TerrainModel
#define _TerrainModel

#include <AzulCore.h>
#include <string>
#include "Colors.h"

class Texture;
class BSphere;
class TerrainRect;
class TerrainIterator;
class AABB;

class Terrain
{

public:

	Terrain() = default;
	Terrain(const char* hmPath, Texture* tex, float len, float maxheight, float ytrans, int RepeatU, int RepeatV);
	Terrain(const Terrain&) = delete;
	Terrain& operator = (const Terrain&) = delete;
	~Terrain();

	virtual void DrawTerrain();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the lowest possible y value in the Terrain. </summary>
	///
	/// <remarks>	Haru, 6/3/2023. </remarks>
	/// 
	/// <returns> The lowest possible y value in the Terrain. </returns
	////////////////////////////////////////////////////////////////////////////////////////////////////
	float GetMinHeight();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the side length of the Terrain. </summary>
	///
	/// <remarks>	Haru, 6/3/2023. </remarks>
	/// 
	/// <returns> The side length of the Terrain. </returns
	////////////////////////////////////////////////////////////////////////////////////////////////////
	float GetSideLength();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets an iterator for the cell that a point is above or below. </summary>
	///
	/// <remarks>	Haru, 5/3/2023. </remarks>
	///
	/// <param name="pos">	The point. </param>
	/// 
	/// <returns> Terrain iterator containing the row and col (including those outside of the grid). </returns
	////////////////////////////////////////////////////////////////////////////////////////////////////
	TerrainIterator CellFromPos(const Vect& pos) const;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the data for the cells that a BSphere is above or below. </summary>
	///
	/// <remarks>	Haru, 5/3/2023. </remarks>
	///
	/// <param name="pos">	The BSphere. </param>
	/// 
	/// <returns> The TerrainRect for the cells above or below the BSphere. </returns>
	/// 
	////////////////////////////////////////////////////////////////////////////////////////////////////
	TerrainRect CellsUnderBSphere(const BSphere& bs) const;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the AABB of the cell at i,j. </summary>
	///
	/// <remarks>	Haru, 5/3/2023. </remarks>
	///
	/// <param name="i">	The i value of the cell. </param>
	/// <param name="j">	The j value of the cell. </param>
	/// 
	/// <returns> A const ref to the cell's AABB </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	const AABB& GetCellAABB(int i, int j) const;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets the position of the point on the Terrain that is below or above a point. </summary>
	///
	/// <remarks>	Haru, 5/31/2023. </remarks>
	///
	/// <param name="pos">	The input position. </param>
	/// <param name="posOut">	The output for the position below or above the input. </param>
	/// <param name="normOut">	The output for the normal at that point. </param>
	/// 
	////////////////////////////////////////////////////////////////////////////////////////////////////
	void PosOnTerrain(Vect& pos, Vect& posOut, Vect& normOut);

private:

	Model* p_model;
	GraphicsObject_TextureLight* pGObj_terrainLight;
	GraphicsObject_WireframeConstantColor* pGObj_WF;
	
	float m_y;
	size_t m_side;
	size_t m_pixelWidth;
	float m_sideLen;

	int m_cellCount;
	float m_cellSideLen;
	AABB** m_aabbs;
	AABB* p_nullAABB;

	TerrainIterator* p_begin;
	TerrainIterator* p_end;
	TerrainRect* p_defaultRect;

	Vect* m_vertNormals;
	
	void BuildTerrainModel(std::string heightmapFile, float len, float maxheight, float ytrans, int RepeatU, int RepeatV);
	int TexelIndex(int x, int y);


};



#endif _TerrainModel