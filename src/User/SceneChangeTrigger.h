#ifndef CustomizeTrigger_H
#define CustomizeTrigger_H


#include <AzulCore.h>
#include <vector>

#include "Entity.h"

class Tank;
class Scene;

class SceneChangeTrigger : public Entity
{
public:

	enum class SceneID
	{
		NO_SCENE,
		HUB,
		LEVEL_1,
		LEVEL_2,
		CUSTOMIZE
	};

	SceneChangeTrigger();
	SceneChangeTrigger(Texture* tex);
	SceneChangeTrigger(const SceneChangeTrigger&) = delete;
	SceneChangeTrigger& operator = (const SceneChangeTrigger&) = delete;
	~SceneChangeTrigger();

	void SetTargetScene(SceneID sceneID);
	void UpdateTransform();

	void EnterScene() override;
	void ExitScene() override;

	void Draw() override;
	void Collide(Tank* tank);

private:

	void GoToNextScene();
	void privInit(Texture* tex);
	
	GraphicsObject_TextureLight* p_triggerobj;
	GraphicsObject_TextureLight* p_signobj;

	SceneID m_targetScene;

};

#endif