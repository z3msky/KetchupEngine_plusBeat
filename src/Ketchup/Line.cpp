#include "Line.h"

#include "Visualizer.h"
#include "Camera.h"
#include "Ketchup.h"

Line::Line(const Vect& point, const Vect& vector)
	: m_p(point), m_v(vector)
{

}

void Line::Set(const Vect& point, const Vect& direction)
{
	m_p = point;
	m_v = direction;
}

void Line::SetConnectPoints(const Vect& p1, const Vect& p2)
{
	m_p = p1;
	m_v = p2 - p1;
}

void Line::SetCameraView(Camera* cam)
{
	cam->getPos(m_p);
	cam->getDir(m_v);
}

void Line::SetCameraToPointer(Camera* cam)
{
	// Get mouse coords
	int x;
	int y;
	Ketchup::getMousePosition(x, y);
	float width = (float)Ketchup::GetWidth();
	float height = (float)Ketchup::GetHeight();

	// % of the way left and down on screen
	float xPercent = (float)x / width;
	float yPercent = (float)y / height;

	Vect topLeft;
	Vect topRight;
	Vect bottomLeft;

	// Calc mouse pos on far clip plane
	cam->getFarTopLeft(topLeft);
	cam->getFarTopRight(topRight);
	cam->getFarBottomLeft(bottomLeft);

	Vect RightVec = topRight - topLeft;
	Vect DownVec = bottomLeft - topLeft;
	Vect worldSpaceFar = topLeft + (xPercent * RightVec) + (yPercent * DownVec);

	cam->getPos(m_p);
	m_v = worldSpaceFar - m_p;
}

const Vect& Line::GetPoint() const
{
	return m_p;
}

const Vect& Line::GetDirection() const
{
	return m_v;
}

void Line::Show(const Vect& color)
{
	Vect other = m_p + (10000 * m_v);
	Visualizer::ShowPipe(m_p, other, 0.05f, color);
}