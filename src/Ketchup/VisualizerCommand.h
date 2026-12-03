#ifndef VisualizerCommand_H
#define VisualizerCommand_H

#include <AzulCore.h>
#include "Command.h"

class VisualizerCommand : public Command
{
public:

	VisualizerCommand();

	virtual void SetColor(Vect col);

protected:

	Vect m_color;
};

#endif
