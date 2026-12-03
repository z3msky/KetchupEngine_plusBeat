#ifndef WORLDPLANE_H
#define WORLDPLANE_H

#include "GameObject.h"

class DemoAlarm;
class Tank;

class WorldPlane : public GameObject
{
public:

	WorldPlane();
	WorldPlane(const WorldPlane&) = delete;
	WorldPlane& operator = (const WorldPlane&) = delete;
	~WorldPlane();

	void EnterScene() override;
	void ExitScene() override;

	void Draw() override;

private:

	GraphicsObject_TextureFlat* pGObj_Plane;
	GraphicsObject_ColorNoTexture* pGObj_Axis;

};

#endif