#ifndef UIBase_H
#define UIBase_H

#include <AzulCore.h>
#include <list>

#include "GameObject.h"

class Camera;

class UIBase
{
public:

	UIBase();
	UIBase(const UIBase&) = delete;
	UIBase& operator = (const UIBase&) = delete;
	~UIBase() = default;

	virtual float GetPixX() = 0;
	virtual float GetPixY() = 0;
	virtual float GetPixW() = 0;
	virtual float GetPixH() = 0;

	void SendPosToChildren();
	virtual void UpdateParentValues() {};
	virtual void UpdatePosScale() {};

	virtual void DrawUI() {};
	void DrawChildren();

	void SetChild(UIBase* child);
	void RemoveChild(UIBase* child);

protected:

	float m_relX;
	float m_relY;
	float m_relW;
	float m_relH;

private:

	std::list<UIBase*> m_children;

};

#endif