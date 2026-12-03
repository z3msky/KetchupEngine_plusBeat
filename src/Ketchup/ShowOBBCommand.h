#ifndef ShowOBBCommand_H
#define ShowOBBCommand_H

#include <AzulCore.h>

#include "VisualizerCommand.h"

class OBB;

class ShowOBBCommand : public VisualizerCommand
{
public:

	ShowOBBCommand();
	ShowOBBCommand(const ShowOBBCommand&) = delete;
	ShowOBBCommand& operator = (const ShowOBBCommand&) = delete;
	~ShowOBBCommand() {};

	void SetOBB(const OBB& OBB);
	void Execute() override;

private:

	const OBB* p_OBB;

};

#endif
