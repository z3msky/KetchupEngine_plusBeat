#ifndef OnRailsScene_H
#define OnRailsScene_H

#include "Scene.h"
#include "Track.h"

class Terrain;
class Track;
class TrackDefiner;
class Skybox;
class Tank;
class PlayerTankController;
class DefaultBotTankController;
class TankController;
class BulletFactory;
class CameraController;
class FollowCameraBehavior;
class GodCameraBehavior;
class Wall;
class PostObstacle;
class GoBackSign;

class StageScene : public Scene
{
public:

	StageScene();
	StageScene(const StageScene&) = delete;
	StageScene& operator = (const StageScene&) = delete;
	~StageScene();

	void Init() override;
	void End() override;
	void TopOfFrame() override;

	void AddKill();
	void AddDeath();

private:

	void UpdateScore();

	int m_kills;
	int m_deaths;

	Skybox* p_sb;
	Wall* p_walls[5];
	PostObstacle* p_post[2];

	Tank* p_playerTank;
	PlayerTankController* p_playerController;

	Tank* p_botTanks[3];
	DefaultBotTankController* p_botControllers[3];

	CameraController* p_camController;
	FollowCameraBehavior* p_followCam;
	GodCameraBehavior* p_godCam;

	GoBackSign* p_goBack;

};

#endif