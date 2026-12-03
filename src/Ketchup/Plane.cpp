#include "Plane.h"

#include "Visualizer.h"

Plane::Plane(const Vect& point, const Vect& vector)
	: m_p(point), m_n(vector)
{

}

Plane::Plane(const Vect& p1, const Vect& p2, const Vect& p3)
{
	Set(p1, p2, p3);
}

void Plane::Set(Vect point, Vect normal)
{
	m_p = point;
	m_n = normal;
}

void Plane::Set(Vect p1, Vect p2, Vect p3)
{
	Vect v1 = p2 - p1;
	Vect v2 = p3 - p1;
	m_p = p1;
	m_n = v1.cross(v2);
	m_n.norm();
}

const Vect& Plane::GetPoint() const
{
	return m_p;
}

const Vect& Plane::GetNormal() const
{
	return m_n;
}

void Plane::Show(const Vect& color)
{
	Visualizer::ShowPoint(m_p, 0.05f, color);
	Visualizer::ShowPipe(m_p, m_p + m_n, 0.01f, color);
}