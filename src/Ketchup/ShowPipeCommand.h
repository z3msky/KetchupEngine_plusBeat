#ifndef ShowPipeCommand_H
#define ShowPipeCommand_H

#include <AzulCore.h>

#include "VisualizerCommand.h"

class BSphere;

class ShowPipeCommand : public VisualizerCommand
{
public:

	ShowPipeCommand();
	ShowPipeCommand(const ShowPipeCommand&) = delete;
	ShowPipeCommand& operator = (const ShowPipeCommand&) = delete;
	~ShowPipeCommand() {};

	void SetPosRadius(const Vect& pos1, const Vect& pos2, float rad);
	void Execute() override;

private:

	Vect m_pos1;
	Vect m_pos2;
	float m_rad;

};

#endif
