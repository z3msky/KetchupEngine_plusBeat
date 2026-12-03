#ifndef INPUTABLEAttorney_H
#define INPUTABLEAttorney_H

#include "Inputable.h"

class InputableAttorney
{
public:

	class DeregRef
	{
		friend class KeyListener;
		static KeyListener::StorageListRef GetDeregRef(Inputable* in, InputKey k, KeyEvent ev) { return in->GetDeregRef(k, ev); };
		static void SetDeregRef(Inputable* in, InputKey k, KeyEvent ev, KeyListener::StorageListRef ref) { in->SetDeregRef(k, ev, ref); };
	};

	class Register
	{
		friend class InputRegistrationCommand;
		static void RegisterToScene(Inputable* in, InputKey k, KeyEvent ev) { in->RegisterToScene(k, ev); };
	};

	class Deregister
	{
		friend class InputDeregistrationCommand;
		static void DeregisterFromScene(Inputable* in, InputKey k, KeyEvent ev) { in->DeregisterFromScene(k, ev); };
	};

};

#endif