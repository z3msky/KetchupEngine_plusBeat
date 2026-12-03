#ifndef UIWidget_H
#define UIWidget_H

#include <AzulCore.h>
#include <list>

#include "UIBase.h"

class Camera;

class UIWidget : public UIBase
{
public:

	UIWidget();
	UIWidget(UIWidget* parent);
	UIWidget(const UIWidget&) = delete;
	UIWidget& operator = (const UIWidget&) = delete;
	~UIWidget() = default;

	void SetParent(UIBase* parent);
	void UpdateParentValues() override;

	void SetRelX(float x);
	void SetRelY(float x);
	void SetRelH(float x);
	void SetRelW(float x);

	float GetPixX() override;
	float GetPixY() override;
	float GetPixH() override;
	float GetPixW() override;

protected:

	float m_parentX;
	float m_parentY;
	float m_parentH;
	float m_parentW;

private:

	UIBase* p_parent;

};

#endif