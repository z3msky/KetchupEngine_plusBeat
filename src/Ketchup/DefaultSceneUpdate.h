#ifndef DefaultSceneUpdate_H
#define DefaultSceneUpdate_H

#include "SceneUpdateStrategy.h"

class DefaultSceneUpdate : public SceneUpdateStrategy
{
public:
	DefaultSceneUpdate() {};
	DefaultSceneUpdate(const DefaultSceneUpdate&) = delete;
	DefaultSceneUpdate& operator = (const DefaultSceneUpdate&) = delete;
	virtual ~DefaultSceneUpdate() {};

	virtual void UpdateCurrentScene();
};

#endif