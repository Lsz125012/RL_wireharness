#include "LayoutConstraint.h"

double LayoutConstraint::m_MaxDeltaTheta = 10.0 * PI / 180.0;  //每次允许移动10度（属于配置参数）；
double LayoutConstraint::m_MaxDeltaXY = 10.0;                  //每次允许移动10个单位（属于配置参数）；


//=====================================================
//校准Move2DVector，保证每次调整量不要过大； 
//=====================================================
void LayoutConstraint::CalibrateMoveVector2D(std::shared_ptr<CWireHarnessSegment>& pCurSegment, Vector2D& moveVector2D)
{
	double fMaxDeltaXY = LayoutConstraint::m_MaxDeltaXY;
	if (pCurSegment->GetLength() * sin(LayoutConstraint::m_MaxDeltaTheta) < fMaxDeltaXY)
	{
		fMaxDeltaXY = pCurSegment->GetLength() * sin(LayoutConstraint::m_MaxDeltaTheta);
	}

	double x = moveVector2D.X();
	double y = moveVector2D.Y();
	if (moveVector2D.X() > fMaxDeltaXY)
	{
		x = moveVector2D.X();
	}
	if (moveVector2D.Y() > fMaxDeltaXY)
	{
		y = moveVector2D.Y();
	}
	moveVector2D.SetXY(x, y);
	return;
}

LayoutConstraint::LayoutConstraint()
{
	m_fWeight = 1.0;
	m_MoveVector2D.SetXY(0.0, 0.0);
}

void LayoutConstraint::SetWeight(double fWeight)
{
	m_fWeight = fWeight;
}

double LayoutConstraint::GetWeight()
{
	return m_fWeight;
}

Vector2D LayoutConstraint::GetMoveVector2D()
{
	return m_MoveVector2D;
}
