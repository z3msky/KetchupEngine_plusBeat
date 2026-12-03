#ifndef KEYLISTENER_H
#define KEYLISTENER_H

#include <list>
#include <AzulCore.h>

#include "InputKey.h"

enum class KeyEvent;
class Inputable;

class KeyListener
{
public:

	using StorageList = std::list<Inputable*>;
	using StorageListRef = StorageList::iterator;

	KeyListener(InputKey key);
	KeyListener() = delete;
	KeyListener(const KeyListener&) = delete;
	KeyListener& operator = (const KeyListener&) = delete;
	~KeyListener() {};

	void TestKey();
	void Register(Inputable* in, KeyEvent ev);
	void Deregister(Inputable* in, KeyEvent ev);

private:

	void TriggerPressedCallbacks();
	void TriggerReleasedCallbacks();

	InputKey m_key;
	bool m_lastKeyPressedState;

	StorageList m_registeredForPressed;
	StorageList m_registeredForReleased;

};

#endif
