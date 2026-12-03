#ifndef DrawableManager_H
#define DrawableManager_H

#include <list>

class Drawable;

class DrawableManager
{
public:

	using StorageList = std::list<Drawable*>;
	using StorageListRef = StorageList::iterator;

	DrawableManager() = default;
	DrawableManager(const DrawableManager&) = delete;
	DrawableManager& operator = (const DrawableManager&) = delete;
	~DrawableManager() = default;

	void Register(Drawable* dr);
	void Deregister(Drawable* dr);
	void Process();

private:

	StorageList m_elements;
};

#endif