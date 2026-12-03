#ifndef UPDATABLEMANAGER_H
#define UPDATABLEMANAGER_H

#include <list>

class Updatable;

class UpdatableManager
{
public:

	using StorageList = std::list<Updatable*>;
	using StorageListRef = StorageList::iterator;

	UpdatableManager() = default;
	UpdatableManager(const UpdatableManager&) = delete;
	UpdatableManager& operator = (const UpdatableManager&) = delete;
	~UpdatableManager() = default;

	void Register(Updatable* up);
	void Deregister(Updatable* up);
	void Process();

private:

	StorageList m_elements;
};

#endif