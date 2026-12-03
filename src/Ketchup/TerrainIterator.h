#ifndef TerrainIterator_H
#define TerrainIterator_H

#include "Colors.h"

class TerrainRect;
class AABB;

class TerrainIterator
{
public:

	TerrainIterator() = delete;
	TerrainIterator(int i, int j, TerrainRect* rect);
	TerrainIterator(const TerrainIterator&);
	TerrainIterator(const TerrainIterator& other, TerrainRect* rect);
	TerrainIterator& operator = (const TerrainIterator&);
	~TerrainIterator() = default;

	bool operator == (const TerrainIterator&);
	bool operator != (const TerrainIterator&);
	TerrainIterator& operator++();

	bool IsOutOfBounds();
	bool IsBorder();
	void ShowAABB(const Vect& color = Colors::Blue);
	const AABB& GetAABB();

private:

	int m_i;
	int m_j;
	TerrainRect* p_rect;

	friend class TerrainIteratorAttorney;
	int GetI();
	int GetJ();
};

#endif
