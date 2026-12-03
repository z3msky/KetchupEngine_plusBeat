/*

#ifndef BattleScene_H
#define BattleScene_H

#include "Scene.h"

class Skybox;
class Walls;

class BattleScene : public Scene
{
public:

	BattleScene();
	BattleScene(const BattleScene&) = delete;
	BattleScene& operator = (const BattleScene&) = delete;
	~BattleScene();

	void Init() override;
	void End() override;
	void TopOfFrame() override;

private:

	Skybox* p_sb;

};

#endif#pragma once
//*/