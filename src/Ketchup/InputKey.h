#ifndef InputKey_H
#define InputKey_H

#include <AzulCore.h>

class InputKey
{
public:

	enum class InputType { MOUSE, KEYBOARD };

	InputKey(AZUL_KEY key);
	InputKey(AZUL_MOUSE mbutton);
	InputKey(const InputKey&);

	InputKey() = delete;
	InputKey& operator = (const InputKey&) = delete;
	~InputKey() {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Query if the input corresponding to the InputKey is currently pressed. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <returns>	True if down, false if not. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	bool IsPressed();

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Returns whether the InputKey corresponds to an AZUL_KEY or AZUL_MOUSE </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <returns>	The input type. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	InputType GetInputType() const;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets AZUL_KEY value of the InputKey. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <returns>	The AZUL_KEY value. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	AZUL_KEY GetKBVal() const;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Gets AZUL_MOUSE value of the InputKey. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <returns>	The AZUL_MOUSE value. </returns>
	////////////////////////////////////////////////////////////////////////////////////////////////////

	AZUL_MOUSE GetMouseVal() const;


private:

	friend bool operator==(const InputKey& left, const InputKey& right)
	{
		InputKey::InputType type = left.m_type;

		if (type == InputKey::InputType::KEYBOARD)
		{
			return type == right.m_type && left.m_key.kb == right.m_key.kb;
		}
		else
		{
			return type == right.m_type && left.m_key.mouse == right.m_key.mouse;
		}
	};

	friend bool operator<(const InputKey& left, const InputKey& right)
	{
		InputKey::InputType type = left.m_type;

		if (type == InputKey::InputType::KEYBOARD)
		{
			return left.m_key.kb < right.m_key.kb;
		}
		else
		{
			return left.m_key.mouse < right.m_key.mouse;
		}
	}

	union KeyData
	{
		AZUL_KEY kb;
		AZUL_MOUSE mouse;
	};

	InputType m_type;
	KeyData m_key;

};

#endif