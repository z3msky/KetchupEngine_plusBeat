#ifndef TitleScene_H
#define TitleScene_H

#include <string>
#include "Scene.h"

class RotatingSkybox;
class TitleMenu;

class TitleScene : public Scene
{
public:

	TitleScene();
	TitleScene(const TitleScene&) = delete;
	TitleScene& operator = (const TitleScene&) = delete;
	~TitleScene();

	void Init() override;
	void End() override;
	void TopOfFrame() override;

private:

	RotatingSkybox* p_sb;
	TitleMenu* p_menu;

	

};

#endif