#ifndef TankMovementInputs_H
#define TankMovementInputs_H

struct TankMovementInput
{
	TankMovementInput() {};
	TankMovementInput(const TankMovementInput& other)
	{
		GoForward = other.GoForward;
		GoBackward = other.GoBackward;
		TurnLeft = other.TurnLeft;
		TurnRight = other.TurnRight;
		TriggerDown = other.TriggerDown;
	}

	bool GoForward = false;
	bool GoBackward = false;
	bool TurnLeft = false;
	bool TurnRight = false;
	bool TriggerDown = false;
};

#endif