#include "InputKey.h"

InputKey::InputKey(AZUL_KEY key)
	: m_type(InputType::KEYBOARD)
{
	m_key.kb = key;
}

InputKey::InputKey(AZUL_MOUSE mbutton)
	: m_type(InputType::MOUSE)
{
	m_key.mouse = mbutton;
}

InputKey::InputKey(const InputKey& other)
	: m_type(other.m_type), m_key(other.m_key)
{
}

bool InputKey::IsPressed()
{
	bool down = false;

	if (m_type == InputType::KEYBOARD)
	{
		down = Keyboard::GetKeyState(m_key.kb);
	}
	else
	{
		down = Mouse::GetKeyState(m_key.mouse);
	}

	return down;
}

InputKey::InputType InputKey::GetInputType() const
{
	return m_type;
}

AZUL_KEY InputKey::GetKBVal() const
{
	assert(m_type == InputType::KEYBOARD);
	return m_key.kb;
}

AZUL_MOUSE InputKey::GetMouseVal() const
{
	assert(m_type == InputType::MOUSE);
	return m_key.mouse;
}
