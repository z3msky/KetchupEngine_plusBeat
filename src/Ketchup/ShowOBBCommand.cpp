#include "ShowOBBCommand.h"
#include "VisualizerAttorney.h"
#include "Colors.h"

ShowOBBCommand::ShowOBBCommand()
	: p_OBB(nullptr)
{

}

void ShowOBBCommand::SetOBB(const OBB& OBB)
{
	p_OBB = &OBB;
}

void ShowOBBCommand::Execute()
{
	VisualizerAttorney::ShowOBB::RenderOBB(*p_OBB, m_color);
}