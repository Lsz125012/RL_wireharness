#pragma once
class Point2D
{
public:
	Point2D()
	{
		m_x = 0.0;
		m_y = 0.0;
	}
	Point2D(double x, double y)
	{
		m_x = x;
		m_y = y;
	}
public:
	double m_x, m_y;
};



