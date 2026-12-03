#ifndef TerrainRect_H
#define TerrainRect_H

#include "TerrainIterator.h"

class TerrainIterator;
class TerrainRect
{
public:

	TerrainRect() = delete;
	TerrainRect(TerrainIterator min, TerrainIterator max);
	TerrainRect(const TerrainRect&);
	TerrainRect& operator = (const TerrainRect&) = delete;
	~TerrainRect() = default;

	TerrainIterator begin();
	TerrainIterator end();

private:

	TerrainIterator m_begin;
	TerrainIterator m_max;
	TerrainIterator m_end;

	friend class TerrainRectAttorney;

	int GetMinI();
	int GetMaxI();
	int GetMinJ();
	int GetMaxJ();


};

#endif
