#ifndef DemoScene_H
#define DemoScene_H

#include "Scene.h"

class WorldPlane;
class Skybox;

class DemoScene : public Scene
{
public:

	DemoScene();
	DemoScene(const DemoScene&) = delete;
	DemoScene& operator = (const DemoScene&) = delete;
	~DemoScene();

private:

	void Init() override;
	void End() override;

	WorldPlane* p_wp;
	Skybox* p_sb;

};

#endif