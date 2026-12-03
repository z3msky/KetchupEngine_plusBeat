#include "InputableManager.h"
#include "KeyListener.h"

InputableManager::InputableManager()
{
}

InputableManager::~InputableManager()
{
	for each (KeyListenerPair p in m_listeners)
	{
		delete p.second;
	}
}

void InputableManager::Process()
{
	for each (KeyListenerPair p in m_listeners)
	{
		p.second->TestKey();
	}
}

void InputableManager::Register(Inputable* in, InputKey k, KeyEvent ev)
{
	ListenerMap::iterator iter = m_listeners.find(k);
	KeyListener* listener;

	if (iter == m_listeners.end())
	{
		// create new listener if none exists for specified key
		listener = new KeyListener(k);
		m_listeners.insert({ k, listener});
	}
	else
	{
		// otherwise get existing listener
		listener = iter->second;
	}

	// register inputable to listener
	listener->Register(in, ev);
	//Trace::out("%i listeners\n", m_listeners.size());
}

void InputableManager::Deregister(Inputable* in, InputKey k, KeyEvent ev)
{
	ListenerMap::iterator iter = m_listeners.find(k);
	assert(iter != m_listeners.end()); // listener exists
	
	KeyListener* listener = iter->second;
	listener->Deregister(in, ev);
}