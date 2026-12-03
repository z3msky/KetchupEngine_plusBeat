#include "Scene.h"

class CameraController;
class Tank;
class TankCustomizer;
class TankController; 
class LookAtCameraBehavior;

class CustomizeTankScene : public Scene
{
public:

	CustomizeTankScene();
	CustomizeTankScene(const CustomizeTankScene&) = delete;
	CustomizeTankScene& operator = (const CustomizeTankScene&) = delete;
	~CustomizeTankScene() = default;

	void Init();
	void End();

private:

	Tank* p_tank;
	TankController* p_tankController;

	TankCustomizer* p_tankCustomizer;


	CameraController* p_camController;
	LookAtCameraBehavior* p_camBehavior;
};