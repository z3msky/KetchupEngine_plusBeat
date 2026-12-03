#include "UpdatableManager.h"
#include "UpdatableAttorney.h"

void UpdatableManager::Register(Updatable* up)
{
	StorageListRef ref = m_elements.insert(m_elements.end(), up);
	UpdatableAttorney::DeregRef::SetDeregRef(up, ref);
}

void UpdatableManager::Deregister(Updatable* up)
{
	StorageListRef ref = UpdatableAttorney::DeregRef::GetDeregRef(up);
	m_elements.erase(ref);
}

void UpdatableManager::Process()
{
	for each (Updatable * up in m_elements)
	{
		up->Update();
	}
}