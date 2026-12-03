#ifndef ShowAABBCommand_H
#define ShowAABBCommand_H

#include <AzulCore.h>

#include "VisualizerCommand.h"

class AABB;

class ShowAABBCommand : public VisualizerCommand
{
public:

	ShowAABBCommand();
	ShowAABBCommand(const ShowAABBCommand&) = delete;
	ShowAABBCommand& operator = (const ShowAABBCommand&) = delete;
	~ShowAABBCommand() {};

	void SetAABB(const Vect& min, const Vect& max);
	void Execute() override;

private:

	Vect m_min;
	Vect m_max;

};

#endif
