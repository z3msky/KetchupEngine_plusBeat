#include "Entity.h"
#include "SceneManager.h"
#include "Camera.h"
#include "KMath.h"

Transform& Entity::GetTransform()
{
	return m_transform;
}