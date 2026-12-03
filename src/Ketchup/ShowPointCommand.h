#ifndef ShowPointCommand_H
#define ShowPointCommand_H

#include <AzulCore.h>

#include "VisualizerCommand.h"

class BSphere;

class ShowPointCommand : public VisualizerCommand
{
public:

	ShowPointCommand();
	ShowPointCommand(const ShowPointCommand&) = delete;
	ShowPointCommand& operator = (const ShowPointCommand&) = delete;
	~ShowPointCommand() {};

	void SetPosRadius(const Vect& pos, float rad);
	void Execute() override;

private:

	Vect m_pos;
	float m_rad;

};

#endif
