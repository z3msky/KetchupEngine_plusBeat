#include "ShaderManager.h"

ShaderManager* ShaderManager::p_instance;
const ShaderManager::MapKey ShaderManager::spriteKey = "sprite";
const ShaderManager::MapKey ShaderManager::textureLightKey = "textureLight";
const ShaderManager::MapKey ShaderManager::colorConstantKey = "colorConstant";

ShaderManager::ShaderManager()
{
	privLoad(spriteKey, "spriteRender");
	privLoad(textureLightKey, "textureLightRender");
	privLoad(colorConstantKey, "colorConstantRender");
}

ShaderManager* ShaderManager::Instance()
{
	if (!p_instance) p_instance = new ShaderManager();
	return p_instance;
}

void ShaderManager::Load(MapKey k, const char* const path)
{
	Instance()->privLoad(k, path);
}

void ShaderManager::privLoad(MapKey k, const char* const path)
{
	// check for duplicate keys
	assert(shaders.find(k) == shaders.end() && "Shader name conflict");

	ShaderObject* s = new ShaderObject(path);
	shaders.insert(std::pair<std::string, ShaderObject*>(k, s));
}

ShaderObject* ShaderManager::Get(MapKey k)
{
	auto iter = Instance()->shaders.find(k);

	// check that key exists
	assert(iter != Instance()->shaders.end() && "Shader does not exist");

	return iter->second;
}

void ShaderManager::Free()
{
	if (p_instance) delete p_instance;
	p_instance = nullptr;
}

ShaderManager::~ShaderManager()
{
	for each (std::pair<std::string, ShaderObject*> p in shaders)
	{
		delete p.second;
	}
}
