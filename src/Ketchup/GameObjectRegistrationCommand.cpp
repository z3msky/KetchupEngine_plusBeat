#include "GameObjectRegistrationCommand.h"
#include "GameObjectAttorney.h"

GameObjectRegistrationCommand::GameObjectRegistrationCommand(GameObject* go)
	: p_go(go)
{
}

void GameObjectRegistrationCommand::Execute()
{
	GameObjectAttorney::Registration::TriggerSceneEntry(p_go);
}