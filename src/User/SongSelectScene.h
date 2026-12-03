#ifndef SongSelectScene_H
#define SongSelectScene_H

#include <string>
#include "Scene.h"

class RotatingSkybox;
class SongLibrary;
class GoBackSign;

class SongSelectScene : public Scene
{
public:

	SongSelectScene();
	SongSelectScene(const SongSelectScene&) = delete;
	SongSelectScene& operator = (const SongSelectScene&) = delete;
	~SongSelectScene();

	void Init() override;
	void End() override;
	void TopOfFrame() override;

private:

	RotatingSkybox* p_sb;
	SongLibrary* p_songLib;
	GoBackSign* p_goBack;

	bool m_allowGoBack;

};

#endif