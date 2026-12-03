#ifndef GAMEOBJECTDEREGISTRATIONCOMMAND_H
#define GAMEOBJECTDEREGISTRATIONCOMMAND_H

#include "SceneRegistrationCommand.h"
#include "GameObject.h"

class GameObjectDeregistrationCommand : public SceneRegistrationCommand
{
public:

	GameObjectDeregistrationCommand() = delete;
	GameObjectDeregistrationCommand(GameObject* go);
	GameObjectDeregistrationCommand(const GameObjectDeregistrationCommand&) = delete;
	GameObjectDeregistrationCommand& operator = (const GameObjectDeregistrationCommand&) = delete;
	~GameObjectDeregistrationCommand() = default;

	void Execute() override;

private:

	GameObject* p_go;

};

#endif
