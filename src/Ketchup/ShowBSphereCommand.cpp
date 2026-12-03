#include "ShowBSphereCommand.h"
#include "VisualizerAttorney.h"
#include "Colors.h"

ShowBSphereCommand::ShowBSphereCommand()
{

}

void ShowBSphereCommand::SetBSphere(const BSphere& bs)
{
	p_aabb = &bs;
}

void ShowBSphereCommand::Execute()
{
	VisualizerAttorney::ShowBSphere::RenderBSphere(*p_aabb, m_color);
}