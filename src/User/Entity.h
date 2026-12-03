#ifndef ENTITY_H
#define ENTITY_H

#include "GameObject.h"
#include "Transform.h"

class Entity : public GameObject
{
public:

	Entity() {};
	Entity(const Entity&) = delete;
	Entity& operator = (const Entity&) = delete;
	virtual ~Entity() {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Returns a reference to the Entity's transform. </summary>
	///
	/// <remarks>	Haru, 3/8/2023. </remarks>
	///
	/// <returns>	The transform. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	Transform& GetTransform();

protected:

	Transform m_transform;

};

#endif