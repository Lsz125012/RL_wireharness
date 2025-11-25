#include "LayoutConstraint_Angle.h"
#include <future>
#include <thread>
LayoutConstraint_Angle::LayoutConstraint_Angle()
{
	m_fMaxAllowedAngle = PI / 4.0;
	m_fDesiredAngle = PI / 6.0;
	m_fAngleScaling = 10.0 * PI / 180.0; //sigmoid(1*x)接近于1；
	m_fAngleScaling = 3.0 * PI / 180.0;
	m_fWeightForHardConstraint = 1.0;
	m_fWeightForSoftConstraint = 1.0 / 3.0;
	SetWeight(1.0);
}

bool LayoutConstraint_Angle::InitConfiguration(Json::Value root)
{
	m_fMaxAllowedAngle = root["Angle"]["m_fMaxAllowedAngle"].asDouble();
	m_fDesiredAngle = root["Angle"]["m_fDesiredAngle"].asDouble();
	m_fAngleScaling = root["Angle"]["m_fAngleScaling"].asDouble();
	m_fWeightForHardConstraint = root["Angle"]["m_fWeightForHardConstraint"].asDouble();
	m_fWeightForSoftConstraint = root["Angle"]["m_fWeightForSoftConstraint"].asDouble();
	SetWeight(root["Angle"]["m_FAngleWeight"].asDouble());
	return true;
}
bool LayoutConstraint_Angle::SetConfigurationForSpecialSegment(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList)
{
	return true;
}
//=======================================================
//Function:计算角度运动矢量
//Author:高景一
//CreateTime:2022-12-31
//=======================================================
bool LayoutConstraint_Angle::CalculateMoveVector2D(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList)
{
	SetConfigurationForSpecialSegment(nIndex, nJndex, SegmentList);
	if (nIndex < 0 || nIndex >= SegmentList.size())
	{
		return false;
	}

	std::shared_ptr<CWireHarnessSegment> pCurSegment = SegmentList[nIndex];

	//负线板线束考虑：如果标志位为非负数，则为负线板线束，角度约束下的调整矢量为0
	if (pCurSegment->m_nNegativePlateNum >= 0)
	{
		m_MoveVector2D.SetXY(0.0, 0.0);
		return true;
	}

	double fDeltaAngle = CalculateDeltaTheta(pCurSegment);

	double fCurAngleToXAxis = pCurSegment->GetAngleToXAxis();
	double fNewAngleToXAxis = fCurAngleToXAxis - fDeltaAngle;
	double fLength = pCurSegment->GetLength();

	double deltaX, deltaY;
	deltaX = fLength * (cos(fNewAngleToXAxis) - cos(fCurAngleToXAxis));
	deltaY = fLength * (sin(fNewAngleToXAxis) - sin(fCurAngleToXAxis));

	m_MoveVector2D.SetXY(deltaX, deltaY); //保存结果；
	//对移动变量进行校正，避免移动距离过大，或转动角度过大；
	LayoutConstraint::CalibrateMoveVector2D(pCurSegment, m_MoveVector2D);
	return true;
}
//=======================================================
//Function:设置当前线束对于角度约束参数的设置
//Author:陈绩
//CreateTime:2023-4-19
//=======================================================
bool LayoutConstraint_Angle::SetConfiguration(const WireHarnessSegmentPointer& Segment)
{
	m_fMaxAllowedAngle = Segment->GetMaxAllowedAngle();
	m_fDesiredAngle = Segment->GetDesiredAngle();
	SetWeight(Segment->GetAngleWeight());
	return true;
}
//=======================================================
//Function:分段计算角度变化量
//Author:高景一
//CreateTime:2022-12-31
//=======================================================
double LayoutConstraint_Angle::CalculateDeltaTheta(std::shared_ptr<CWireHarnessSegment>& pCurSegment)
{
	double DeltaTheta = 0.0;
	double CurTheta = fabs(pCurSegment->GetAngle());
	//大于90度的情况下，取互补角做负delta运算
	if (CurTheta > PI / 2)
	{
		CurTheta = PI - CurTheta;
		if (CurTheta < m_fDesiredAngle)// 角度 < 30
		{
			DeltaTheta = 0.0;
		}
		else if (CurTheta < m_fMaxAllowedAngle)//30<角度<45
		{
			DeltaTheta = -(CurTheta - m_fDesiredAngle) * m_fWeightForSoftConstraint;
		}
		else         //角度>45
		{
			DeltaTheta = -((CurTheta - m_fMaxAllowedAngle) * m_fWeightForHardConstraint + (m_fMaxAllowedAngle - m_fDesiredAngle) * m_fWeightForSoftConstraint);
		}
	}
	else
	{
		if (CurTheta < m_fDesiredAngle)// 角度 < 30
		{
			DeltaTheta = 0.0;
		}
		else if (CurTheta < m_fMaxAllowedAngle)//30<角度<45
		{
			DeltaTheta = (CurTheta - m_fDesiredAngle) * m_fWeightForSoftConstraint;
		}
		else         //角度>45
		{
			DeltaTheta = (CurTheta - m_fMaxAllowedAngle) * m_fWeightForHardConstraint + (m_fMaxAllowedAngle - m_fDesiredAngle) * m_fWeightForSoftConstraint;
		}
	}
	if (pCurSegment->GetAngle() < 0)
	{
		DeltaTheta = -DeltaTheta;
	}
	return DeltaTheta;
}
