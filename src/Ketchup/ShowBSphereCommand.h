#ifndef ShowBSphereCommand_H
#define ShowBSphereCommand_H

#include <AzulCore.h>

#include "VisualizerCommand.h"

class BSphere;

class ShowBSphereCommand : public VisualizerCommand
{
public:

	ShowBSphereCommand();
	ShowBSphereCommand(const ShowBSphereCommand&) = delete;
	ShowBSphereCommand& operator = (const ShowBSphereCommand&) = delete;
	~ShowBSphereCommand() {};

	void SetBSphere(const BSphere& bs);
	void Execute() override;

private:

	const BSphere* p_aabb;

};

#endif
