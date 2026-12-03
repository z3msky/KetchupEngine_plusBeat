#include "ShowAABBCommand.h"
#include "VisualizerAttorney.h"
#include "Colors.h"

ShowAABBCommand::ShowAABBCommand()
	: m_min(), m_max()
{

}

void ShowAABBCommand::SetAABB(const Vect& min, const Vect& max)
{
	m_min = min;
	m_max = max;
}

void ShowAABBCommand::Execute()
{
	VisualizerAttorney::ShowAABB::RenderAABB(m_min, m_max, m_color);
}