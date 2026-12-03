#include "TerrainIterator.h"
#include "SceneManager.h"
#include "Scene.h"
#include "Terrain.h"
#include "TerrainRectAttorney.h"
#include "AABB.h"
#include "Visualizer.h"

TerrainIterator::TerrainIterator(int i, int j, TerrainRect* rect)
	: m_i(i), m_j(j), p_rect(rect)
{
}

TerrainIterator::TerrainIterator(const TerrainIterator& other)
{
	m_i = other.m_i;
	m_j = other.m_j;
	p_rect = other.p_rect;
}

TerrainIterator::TerrainIterator(const TerrainIterator& other, TerrainRect* rect)
{
	m_i = other.m_i;
	m_j = other.m_j;
	p_rect = rect;
}

TerrainIterator& TerrainIterator::operator = (const TerrainIterator& other)
{
	m_i = other.m_i;
	m_j = other.m_j;
	p_rect = other.p_rect;
	return *this;
}

bool TerrainIterator::operator == (const TerrainIterator& other)
{
	return m_i == other.m_i && m_j == other.m_j && p_rect == other.p_rect;
}

bool TerrainIterator::operator != (const TerrainIterator& other)
{
	return !(*this == other);
}

TerrainIterator& TerrainIterator::operator++()
{
	m_j++;
	if (m_j > TerrainRectAttorney::Get::MaxJ(p_rect))
	{
		m_j = TerrainRectAttorney::Get::MinJ(p_rect);
		m_i++;
	}
	return *this;
}

bool TerrainIterator::IsOutOfBounds()
{
	if (m_i > TerrainRectAttorney::Get::MaxI(p_rect)) return true;
	if (m_i < TerrainRectAttorney::Get::MinI(p_rect)) return true;
	if (m_j > TerrainRectAttorney::Get::MaxJ(p_rect)) return true;
	if (m_j < TerrainRectAttorney::Get::MinJ(p_rect)) return true;
	return false;
}

bool TerrainIterator::IsBorder()
{
	if (m_i == TerrainRectAttorney::Get::MaxI(p_rect)) return true;
	if (m_i == TerrainRectAttorney::Get::MinI(p_rect)) return true;
	if (m_j == TerrainRectAttorney::Get::MaxJ(p_rect)) return true;
	if (m_j == TerrainRectAttorney::Get::MinJ(p_rect)) return true;
	return false;
}

const AABB& TerrainIterator::GetAABB()
{
	return SceneManager::GetCurrentScene()->GetTerrain()->GetCellAABB(m_i, m_j);
}

void TerrainIterator::ShowAABB(const Vect& color)
{
	Visualizer::ShowAABB(GetAABB(), color);
}

int TerrainIterator::GetI()
{
	return m_i;
}

int TerrainIterator::GetJ()
{
	return m_j;
}