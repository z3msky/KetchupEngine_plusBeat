#ifndef SCENEUPDATESTRATEGY_H
#define SCENEUPDATESTRATEGY_H

class SceneUpdateStrategy
{
public:
	SceneUpdateStrategy() {};
	SceneUpdateStrategy(const SceneUpdateStrategy&) = delete;
	SceneUpdateStrategy& operator = (const SceneUpdateStrategy&) = delete;
	virtual ~SceneUpdateStrategy() {};

	virtual void UpdateCurrentScene() = 0;
};

#endif