#ifndef SceneSelectorItem_H
#define SceneSelectorItem_H

#include <list>
#include <string>

#include "SelectorListItem.h"

class Scene;

class SceneSelectorItem : public SelectorListItem
{
public:

	SceneSelectorItem() = delete;
	SceneSelectorItem(std::string text, Scene* scene);
	SceneSelectorItem(const SceneSelectorItem&) = delete;
	SceneSelectorItem& operator = (const SceneSelectorItem&) = delete;
	~SceneSelectorItem();

	void Execute() override;

private:

	Scene* p_scene;

};

#endif