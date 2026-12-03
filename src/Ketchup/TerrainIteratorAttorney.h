#ifndef TerrainIteratorAttorney_H
#define TerrainIteratorAttorney_H

#include "TerrainIterator.h"

class TerrainIteratorAttorney
{
public:

	class Get
	{
		friend class TerrainRect;
		friend class Terrain;

		static int I(TerrainIterator* ti) { return ti->GetI();  };
		static int J(TerrainIterator* ti) { return ti->GetJ();  };
	};
};

#endif
