#ifndef NULLSCENE_H
#define NULLSCENE_H

#include "Scene.h"

class NullScene : public Scene
{
public:
	NullScene() {};
	NullScene(const NullScene&) = delete;
	NullScene& operator = (const NullScene&) = delete;
	virtual ~NullScene() {};

	void Init() override { Trace::out("Start Null Scene\n"); };
	void End() override { Trace::out("End Null Scene\n"); };
};

#endif