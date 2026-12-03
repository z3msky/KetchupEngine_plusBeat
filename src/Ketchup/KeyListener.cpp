#include "KeyListener.h"
#include "KeyEvent.h"
#include "InputableAttorney.h"

KeyListener::KeyListener(InputKey key)
	: m_key(key), m_lastKeyPressedState(false)
{
}

void KeyListener::Register(Inputable* in, KeyEvent ev)
{
	StorageListRef ref;

	switch (ev)
	{
	case KeyEvent::KEY_PRESSED:
		ref = m_registeredForPressed.insert(m_registeredForPressed.end(), in);
		break;

	case KeyEvent::KEY_RELEASED:
		ref = m_registeredForReleased.insert(m_registeredForReleased.end(), in);
		break;

	default:
		assert(false && "Bad key event on KeyListener Registration");
		break;
	}

	InputableAttorney::DeregRef::SetDeregRef(in, m_key, ev, ref);

	//Trace::out("%d press, %d release     In listener\n", m_registeredForPressed.size(), m_registeredForReleased.size());
}

void KeyListener::Deregister(Inputable* in, KeyEvent ev)
{
	StorageListRef ref = InputableAttorney::DeregRef::GetDeregRef(in, m_key, ev);

	switch (ev)
	{
	case KeyEvent::KEY_PRESSED:
		m_registeredForPressed.erase(ref);
		break;

	case KeyEvent::KEY_RELEASED:
		m_registeredForReleased.erase(ref);
		break;

	default:
		assert(false && "Bad key event on KeyListener Registration");
		break;
	}

	//Trace::out("%d press, %d release     In listener\n", m_registeredForPressed.size(), m_registeredForReleased.size());
}

void KeyListener::TestKey()
{
	bool currKeyPressedState = m_key.IsPressed();

	if (currKeyPressedState != m_lastKeyPressedState)
	{
		if (currKeyPressedState == true)
		{
			TriggerPressedCallbacks();
		}
		else
		{
			TriggerReleasedCallbacks();
		}
	}
	
	m_lastKeyPressedState = currKeyPressedState;
}

void KeyListener::TriggerPressedCallbacks()
{
	if (m_key.GetInputType() == InputKey::InputType::KEYBOARD)
	{
		for each (Inputable * i in m_registeredForPressed)
		{
			i->KeyPressed(m_key.GetKBVal());
		}
	}
	else
	{
		for each (Inputable * i in m_registeredForPressed)
		{
			i->KeyPressed(m_key.GetMouseVal());
		}
	}
}

void KeyListener::TriggerReleasedCallbacks()
{
	if (m_key.GetInputType() == InputKey::InputType::KEYBOARD)
	{
		for each (Inputable * i in m_registeredForPressed)
		{
			i->KeyReleased(m_key.GetKBVal());
		}
	}
	else
	{
		for each (Inputable * i in m_registeredForPressed)
		{
			i->KeyReleased(m_key.GetMouseVal());
		}
	}
}