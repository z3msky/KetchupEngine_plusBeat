#include "ShowPipeCommand.h"
#include "VisualizerAttorney.h"
#include "Colors.h"

ShowPipeCommand::ShowPipeCommand()
	: m_pos1(), m_pos2(), m_rad(0)
{

}

void ShowPipeCommand::SetPosRadius(const Vect& pos1, const Vect& pos2, float rad)
{
	m_pos1 = pos1;
	m_pos2 = pos2;
	m_rad = rad;
}

void ShowPipeCommand::Execute()
{
	VisualizerAttorney::ShowPipe::RenderPipe(m_pos1, m_pos2, m_rad, m_color);
}