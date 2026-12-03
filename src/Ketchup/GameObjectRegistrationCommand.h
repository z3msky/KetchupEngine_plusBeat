#ifndef GAMEOBJECTREGISTRATIONCOMMAND_H
#define GAMEOBJECTREGISTRATIONCOMMAND_H

#include "SceneRegistrationCommand.h"
#include "GameObject.h"

class GameObjectRegistrationCommand : public SceneRegistrationCommand
{
public:

	GameObjectRegistrationCommand() = delete;
	GameObjectRegistrationCommand(GameObject* go);
	GameObjectRegistrationCommand(const GameObjectRegistrationCommand&) = delete;
	GameObjectRegistrationCommand& operator = (const GameObjectRegistrationCommand&) = delete;
	~GameObjectRegistrationCommand() = default;

	void Execute() override;

private:

	GameObject* p_go;

};

#endif
