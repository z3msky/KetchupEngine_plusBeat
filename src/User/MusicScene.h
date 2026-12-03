#ifndef MusicScene_H
#define MusicScene_H

#include <string>
#include "Scene.h"

class WorldPlane;
class Skybox;
class Lane;
class CameraController;
class CameraBehavior;
class SongPlayer;
class MidiReader;
class MusicScoreManager;
class PauseMenu;

class MusicScene : public Scene
{
public:

	MusicScene() = delete;
	MusicScene(std::string mapName);
	MusicScene(const MusicScene&) = delete;
	MusicScene& operator = (const MusicScene&) = delete;
	~MusicScene();

	void Pause();
	void Unpause();

private:

	std::string m_mapName;

	void Init() override;
	void End() override;
	void TopOfFrame() override;

	SongPlayer* p_songPlayer;
	MidiReader* p_midiReader;
	MusicScoreManager* p_scoreManager;
	PauseMenu* p_pauseMenu;

	Lane* p_lanes[4];

	Skybox* p_sb;

	CameraController* p_cameraCon;
	CameraBehavior* p_songCam;
	CameraBehavior* p_godCam;

};

#endif