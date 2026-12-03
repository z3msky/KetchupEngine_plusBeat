#include "DrawableManager.h"
#include "DrawableAttorney.h"

void DrawableManager::Register(Drawable* dr)
{
	StorageListRef ref = m_elements.insert(m_elements.end(), dr);
	DrawableAttorney::DeregRef::SetDeregRef(dr, ref);
}

void DrawableManager::Deregister(Drawable* dr)
{
	StorageListRef ref = DrawableAttorney::DeregRef::GetDeregRef(dr);
	m_elements.erase(ref);
}

void DrawableManager::Process()
{
	for each (Drawable * dr in m_elements)
	{
		dr->Draw();
	}
	for each (Drawable * dr in m_elements)
	{
		dr->Draw2D();
	}
}