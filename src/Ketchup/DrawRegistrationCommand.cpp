#include "DrawRegistrationCommand.h"
#include "DrawableAttorney.h"

DrawRegistrationCommand::DrawRegistrationCommand(Drawable* dr)
	: p_dr(dr)
{
}

void DrawRegistrationCommand::Execute()
{
	DrawableAttorney::Register::RegisterToScene(p_dr);
}