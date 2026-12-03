#ifndef INPUTABLEMANAGER_H
#define INPUTABLEMANAGER_H

#include <AzulCore.h>
#include <map>

#include "InputKey.h"

class KeyListener;
class Inputable;
enum class KeyEvent;

class InputableManager
{
public:

	using ListenerMap = std::map<InputKey, KeyListener*>;
	using KeyListenerPair = std::pair<InputKey, KeyListener*>;

	InputableManager();
	InputableManager(const InputableManager&) = delete;
	InputableManager& operator = (const InputableManager&) = delete;
	~InputableManager();

	void Register(Inputable* in, InputKey k, KeyEvent ev);
	void Deregister(Inputable* in, InputKey k, KeyEvent ev);

	void Process();

private:

	ListenerMap m_listeners;

};

#endif