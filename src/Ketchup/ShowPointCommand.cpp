#include "ShowPointCommand.h"
#include "VisualizerAttorney.h"
#include "Colors.h"

ShowPointCommand::ShowPointCommand()
	: m_pos(), m_rad(0)
{

}

void ShowPointCommand::SetPosRadius(const Vect& pos, float radius)
{
	m_pos = pos;
	m_rad = radius;
}

void ShowPointCommand::Execute()
{
	VisualizerAttorney::ShowPoint::RenderPoint(m_pos, m_rad, m_color);
}