#ifndef SWAPSCENEUPDATE_H
#define SWAPSCENEUPDATE_H

#include "SceneUpdateStrategy.h"

class SwapSceneUpdate : public SceneUpdateStrategy
{
public:
	SwapSceneUpdate() {};
	SwapSceneUpdate(const SwapSceneUpdate&) = delete;
	SwapSceneUpdate& operator = (const SwapSceneUpdate&) = delete;
	virtual ~SwapSceneUpdate() {};

	virtual void UpdateCurrentScene();
};

#endif