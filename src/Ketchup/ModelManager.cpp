#include "ModelManager.h"

ModelManager* ModelManager::p_instance;
const ModelManager::MapKey ModelManager::spriteKey = "sprite";
const ModelManager::MapKey ModelManager::unitBoxKey = "unit_box";
const ModelManager::MapKey ModelManager::unitSphereKey = "unit_sphere";

ModelManager::ModelManager()
{
	privLoad(spriteKey, Model::PreMadeModels::UnitSquareXY);
	privLoad(unitBoxKey, "Models/unit_box.azul");
	privLoad(unitSphereKey, Model::PreMadeModels::UnitSphere);
}

ModelManager* ModelManager::Instance()
{
	if (!p_instance) p_instance = new ModelManager();
	return p_instance;
}

void ModelManager::Load(MapKey k, const char* const path)
{
	Instance()->privLoad(k, path);
}

void ModelManager::Load(MapKey k, Model::PreMadeModels pm)
{
	Instance()->privLoad(k, pm);
}

void ModelManager::privLoad(MapKey k, const char* const path)
{
	// check for duplicate keys
	assert(models.find(k) == models.end() && "Model name conflict");

	Model* t = new Model(path);
	models.insert(std::pair<MapKey, Model*>(k, t));
}

void ModelManager::privLoad(MapKey k, Model::PreMadeModels pm)
{
	// check for duplicate keys
	assert(models.find(k) == models.end() && "Model name conflict");

	Model* t = new Model(pm);
	models.insert(std::pair<MapKey, Model*>(k, t));
}

Model* ModelManager::Get(MapKey k)
{
	auto iter = Instance()->models.find(k);

	// check that key exists
	assert(iter != Instance()->models.end() && "Model does not exist");

	return iter->second;
}

void ModelManager::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

ModelManager::~ModelManager()
{
	for each (std::pair<MapKey, Model*> p in models)
	{
		delete p.second;
	}
}
