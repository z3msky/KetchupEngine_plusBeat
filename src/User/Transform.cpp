#include "Transform.h"

Transform::Transform()
	: m_scale(IDENTITY), m_rot(IDENTITY), m_trans(IDENTITY)
{

}

void Transform::SetRotTrans(Matrix rt)
{
	m_rot = Matrix(rt.get(ROW_0), rt.get(ROW_1), rt.get(ROW_2), Vect(0, 0, 0));
	m_trans = Matrix(TRANS, rt.get(ROW_3));
}

void Transform::SetScale(Matrix s)
{
	m_scale = s;
}

void Transform::SetRot(Matrix r)
{
	m_rot = r;
}

void Transform::SetPos(Vect p)
{
	m_trans = Matrix(TRANS, p);
}

Vect Transform::GetPos()
{
	return m_trans.get(ROW_3);
}

Matrix Transform::GetRot()
{
	return m_rot;
}

Matrix Transform::GetTrans()
{
	return m_trans;
}

Vect Transform::GetFwdVect()
{
	return m_rot.get(ROW_2);
}

const Matrix& Transform::GetWorld()
{
	m_world = m_scale * m_rot * m_trans;
	return m_world;
}

Matrix Transform::GetRotTrans()
{
	return m_rot * m_trans;
}

Matrix Transform::GetScale()
{
	return m_scale;
}
