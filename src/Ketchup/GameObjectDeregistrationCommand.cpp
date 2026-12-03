#include "GameObjectDeregistrationCommand.h"
#include "GameObjectAttorney.h"

GameObjectDeregistrationCommand::GameObjectDeregistrationCommand(GameObject* go)
	: p_go(go)
{
}

void GameObjectDeregistrationCommand::Execute()
{
	GameObjectAttorney::Registration::TriggerSceneExit(p_go);
}