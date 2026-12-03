#include "DrawDeregistrationCommand.h"
#include "DrawableAttorney.h"

DrawDeregistrationCommand::DrawDeregistrationCommand(Drawable* up)
	: p_co(up)
{
}

void DrawDeregistrationCommand::Execute()
{
	DrawableAttorney::Deregister::DeregisterFromScene(p_co);
}