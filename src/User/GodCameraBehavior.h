#ifndef GodCameraBehavior_H
#define GodCameraBehavior_H

#include "CameraBehavior.h"

class GodCameraBehavior : public CameraBehavior
{
public:

	GodCameraBehavior() = delete;
	GodCameraBehavior(CameraController* con);
	GodCameraBehavior(const GodCameraBehavior&) = delete;
	GodCameraBehavior& operator = (const GodCameraBehavior&) = delete;
	virtual ~GodCameraBehavior() {};

	void UpdatePosLookat() override;

	void TranslateLeftRight(float delta);
	void TranslateFwdBack(float delta);
	void TiltUpDown(float ang);
	void TurnLeftRight(float ang);

private:



};

#endif
