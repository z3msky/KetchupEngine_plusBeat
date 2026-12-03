#include "TerrainRect.h"
#include "TerrainIteratorAttorney.h"

TerrainRect::TerrainRect(TerrainIterator min, TerrainIterator max)
	: m_begin(min, this), m_max(max, this), m_end(max)
{
	m_end = m_max;
	++m_end;
}

TerrainRect::TerrainRect(const TerrainRect& other)
	: m_begin(other.m_begin), m_max(other.m_max, this), m_end(other.m_end)
{
}

TerrainIterator TerrainRect::begin()
{
	return TerrainIterator(m_begin);
}

TerrainIterator TerrainRect::end()
{
	return TerrainIterator(m_end);
}

int TerrainRect::GetMinI()
{
	return TerrainIteratorAttorney::Get::I(&m_begin);
}

int TerrainRect::GetMaxI()
{
	return TerrainIteratorAttorney::Get::I(&m_max);
}

int TerrainRect::GetMinJ()
{
	return TerrainIteratorAttorney::Get::J(&m_begin);
}

int TerrainRect::GetMaxJ()
{
	return TerrainIteratorAttorney::Get::J(&m_max);
}