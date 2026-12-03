#include "KSprite.h"

#include "Ketchup.h"
#include "ImageManager.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"
#include "CameraManager.h"
#include "SceneManager.h"
#include "Scene.h"

KSprite::KSprite(std::string imageKey)
{
	privConstruct(ImageManager::Get(imageKey));
}

KSprite::KSprite(Image* image)
{
	privConstruct(image);
}

void KSprite::privConstruct(Image* image)
{
	Rect iRect = *image->pImageRect;
	Rect myRect(0, 0, iRect.width, iRect.height);

	p_image = image;
	p_goSprite = new GraphicsObject_Sprite(
		ModelManager::Get(ModelManager::spriteKey),
		ShaderManager::Get(ShaderManager::spriteKey),
		image,
		&myRect
	);

	m_relWidth = 1;
	m_relHeight = 1;
	UpdateScale();

	// Don't need to update world bc setpos will
	m_rotAngle = 0;
	m_pivotTrans = Matrix(IDENTITY);
	m_rot = Matrix(IDENTITY);

	SetPos(0, 0);
}

KSprite::~KSprite()
{
	delete p_goSprite;
}

void KSprite::UpdateWorld()
{
	m_world = m_pivotTrans * m_scale * m_rot * m_trans;
	
	p_goSprite->SetWorld(m_world);
}

void KSprite::SetPos(float x, float y)
{
	m_trans = Matrix(TRANS, Vect(x, y, 0));
	UpdateWorld();
}

void KSprite::UpdateScale()
{
	m_scale = Matrix(SCALE, m_relWidth, m_relHeight, 1);
	UpdateWorld();
}

void KSprite::SetRelScale(float w, float h)
{
	m_relWidth = w;
	m_relHeight = h;
	UpdateScale();
}

void KSprite::SetRelWidth(float w)
{
	m_relWidth = w;
	UpdateScale();
}

void KSprite::SetRelHeight(float h)
{
	m_relHeight = h;
	UpdateScale();
}

void KSprite::SetPixScale(float w, float h)
{
	m_relWidth = w / p_goSprite->origWidth;
	m_relHeight = h / p_goSprite->origHeight;
	UpdateScale();
}

void KSprite::SetPixWidth(float w)
{
	m_relWidth = w / p_goSprite->origWidth;
	UpdateScale();
}

void KSprite::SetPixHeight(float h)
{
	m_relHeight = h / p_goSprite->origHeight;
	UpdateScale();
}

void KSprite::SetPivot(float x, float y)
{
	float origW = p_goSprite->origWidth;
	float xShift = -x + (origW / 2);
	float origH = p_goSprite->origHeight;
	float yShift = -y + (origH / 2);

	m_pivotTrans = Matrix(TRANS, Vect(xShift, yShift, 0));
	UpdateWorld();
}

void KSprite::SetRot(float angle)
{
	m_rotAngle = angle;

	// negative so positive angle turns clockwise
	m_rot = Matrix(ROT_Z, -m_rotAngle);
	UpdateWorld();
}

float KSprite::GetWidth()
{
	return p_image->pImageRect->width * m_relWidth;
}

float KSprite::GetHeight()
{
	return p_image->pImageRect->height * m_relHeight;
}

void KSprite::Render()
{
	p_goSprite->Render(SceneManager::GetCurrentScene()->GetUICam());
}