#include "Vector2D.h"

Vector2D::Vector2D()
{
	m_fLength = 0.0;
	m_fDirX = 1.0;
	m_fDirY = 0.0;
}

Vector2D::Vector2D(double x, double y)
{
	SetXY(x, y);
}

void Vector2D::SetXY(double x, double y)
{
	m_fDirX = x;
	m_fDirY = y;
	m_fLength = sqrt(x * x + y * y);

	if (m_fLength > 1.0e-5)
	{
		m_fDirX /= m_fLength;
		m_fDirY /= m_fLength;
	}
	return;
}

double Vector2D::X()
{
	return m_fLength * m_fDirX;
}

double Vector2D::Y()
{
	return m_fLength * m_fDirY;
}

double Vector2D::length()
{
	return m_fLength;
}

void Vector2D::SetLength(double flength)
{
	m_fLength = flength;
}

double Vector2D::angle()
{
	if (this->length() < 1.0e-5)
	{
		return 0.0;
	}
	else
	{
		return atan2(m_fDirY, m_fDirX);
	}
}
