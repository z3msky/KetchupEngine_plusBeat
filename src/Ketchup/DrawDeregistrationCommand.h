#ifndef DRAWDEREGISTRATIONCOMMAND_H
#define DRAWDEREGISTRATIONCOMMAND_H

#include "SceneRegistrationCommand.h"
#include "Drawable.h"

class DrawDeregistrationCommand : public SceneRegistrationCommand
{
public:

	DrawDeregistrationCommand() = delete;
	DrawDeregistrationCommand(Drawable* dr);
	DrawDeregistrationCommand(const DrawDeregistrationCommand&) = delete;
	DrawDeregistrationCommand& operator = (const DrawDeregistrationCommand&) = delete;
	~DrawDeregistrationCommand() = default;

	void Execute() override;

private:

	Drawable* p_co;

};

#endif
