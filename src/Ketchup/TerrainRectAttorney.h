#ifndef TerrainRectAttorney_H
#define TerrainRectAttorney_H

#include "TerrainRect.h"

class TerrainRectAttorney
{
public:

	class Get
	{
		friend class TerrainIterator;

		static int MinI(TerrainRect* tr) { return tr->GetMinI(); };
		static int MaxI(TerrainRect* tr) { return tr->GetMaxI(); };
		static int MinJ(TerrainRect* tr) { return tr->GetMinJ(); };
		static int MaxJ(TerrainRect* tr) { return tr->GetMaxJ(); };
	};
};

#endif
