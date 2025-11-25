#pragma once
#include<cmath>
class Vector2D
{
public:
	Vector2D();
	Vector2D(double x, double y);
public:
	void SetXY(double x, double y);
	double X();
	double Y();
	double length();
	void SetLength(double flength);
	double angle();

public://运算符重载；
	friend Vector2D operator +(const Vector2D& left, const Vector2D& right)
	{
		double x = left.m_fLength * left.m_fDirX + right.m_fLength * right.m_fDirX;
		double y = left.m_fLength * left.m_fDirY + right.m_fLength * right.m_fDirY;

		return Vector2D(x, y);
	}

	friend Vector2D operator -(const Vector2D& left, const Vector2D& right)
	{
		double x = left.m_fLength * left.m_fDirX - right.m_fLength * right.m_fDirX;
		double y = left.m_fLength * left.m_fDirY - right.m_fLength * right.m_fDirY;

		return Vector2D(x, y);
	}

	friend Vector2D operator *(const double& left, const Vector2D& right)
	{
		Vector2D result;
		result = right;
		result.m_fLength *= left;

		return result;
	}
	//重载>,<符号，依据向量的长度，（>包含长度相等的情况返回true）
	friend bool operator >(const Vector2D& left, const Vector2D& right)
	{
		if (left.m_fLength >= right.m_fLength)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	friend bool operator <(const Vector2D& left, const Vector2D& right)
	{
		if (left.m_fLength < right.m_fLength)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	friend bool operator ==(const Vector2D& left, const Vector2D& right)
	{
		if (fabs(left.m_fLength - right.m_fLength) < 1.0e-5 && fabs(left.m_fDirX - right.m_fDirX) < 1.0e-5 && fabs(left.m_fDirY - right.m_fDirY) < 1.0e-5)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

private:
	double m_fLength;
	double m_fDirX;
	double m_fDirY;
};

//update of vector, for testing git
