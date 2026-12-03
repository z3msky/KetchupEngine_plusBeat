#ifndef DRAWREGISTRATIONCOMMAND_H
#define DRAWREGISTRATIONCOMMAND_H

#include "SceneRegistrationCommand.h"
#include "Drawable.h"

class DrawRegistrationCommand : public SceneRegistrationCommand
{
public:

	DrawRegistrationCommand() = delete;
	DrawRegistrationCommand(Drawable* dr);
	DrawRegistrationCommand(const DrawRegistrationCommand&) = delete;
	DrawRegistrationCommand& operator = (const DrawRegistrationCommand&) = delete;
	~DrawRegistrationCommand() = default;

	void Execute() override;

private:

	Drawable* p_dr;

};

#endif
