#ifndef ControlsScene_H
#define ControlsScene_H

#include <string>
#include "Scene.h"

class RotatingSkybox;
class TitleMenu;
class GoBackSign;

class ControlsScene : public Scene
{
public:

	ControlsScene();
	ControlsScene(const ControlsScene&) = delete;
	ControlsScene& operator = (const ControlsScene&) = delete;
	~ControlsScene();

	void Init() override;
	void End() override;
	void TopOfFrame() override;

private:

	RotatingSkybox* p_sb;

	GoBackSign* p_goBack;

	bool m_allowGoBack;

	

};

#endif