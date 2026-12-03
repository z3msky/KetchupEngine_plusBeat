#ifndef UICanvas_H
#define UICanvas_H

#include <AzulCore.h>

#include "UIBase.h"

class UICanvas : public UIBase
{
public:

	UICanvas();
	UICanvas(const UICanvas&) = delete;
	UICanvas& operator = (const UICanvas&) = delete;
	~UICanvas() = default;

	void AdjustToWindowSize();

	float GetPixX() override;
	float GetPixY() override;
	float GetPixW() override;
	float GetPixH() override;

private:

	float m_pixW;
	float m_pixH;

};

#endif