#include "LayoutConstraint_Boardline.h"

LayoutConstraint_Boardline::LayoutConstraint_Boardline()
{
	m_fBoardWidth = 1400.0;
	m_fMaxAllowedHeight = 700;
	m_fMinAllowedHeight = -700;
	m_fDesiredDistance = 30;

	m_fWeightForHardConstraint = 1.0;
	m_fWeightForSoftConstraint = 1.0 / 2.0;
	SetWeight(1.0);
}

bool LayoutConstraint_Boardline::InitConfiguration(Json::Value root)
{
	m_fBoardWidth = root["Boardline"]["m_fBoardWidth"].asDouble();
	m_fMaxAllowedHeight = root["Boardline"]["m_fMaxAllowedHeight"].asDouble();
	m_fMinAllowedHeight = root["Boardline"]["m_fMinAllowedHeight"].asDouble();
	m_fDesiredDistance = root["Boardline"]["m_fDesiredDistance"].asDouble();
	m_fWeightForHardConstraint = root["Boardline"]["m_fWeightForHardConstraint"].asDouble();
	m_fWeightForSoftConstraint = root["Boardline"]["m_fWeightForSoftConstraint"].asDouble();
	SetWeight(root["Boardline"]["m_FBoardlineWeight"].asDouble());
	return true;
}

//=======================================================
//Function:计算矢量
//Author:高景一
//CreateTime:2022-12-31
//=======================================================
bool LayoutConstraint_Boardline::CalculateMoveVector2D(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList)
{
	SetConfigurationForSpecialSegment(nIndex, nJndex, SegmentList);
	if (nIndex < 0 || nIndex >= SegmentList.size())
	{
		return false;
	}

	WireHarnessSegmentPointer pCurSegment = SegmentList[nIndex];
	//计算Δx和Δy
	double fDeltaYdistance = CalculateDeltaDistance(pCurSegment);
	double deltaX = 0.0;
	double deltaY = 0.0;
	deltaY += fDeltaYdistance;
	m_MoveVector2D.SetXY(deltaX, deltaY); //保存结果；
	LayoutConstraint::CalibrateMoveVector2D(pCurSegment, m_MoveVector2D);

	return true;
}
//=======================================================
//Function:设置当前线束对于边界约束参数的设置
//Author:陈绩
//CreateTime:2023-4-19
//=======================================================
bool LayoutConstraint_Boardline::SetConfiguration(const WireHarnessSegmentPointer& Segment)
{
	SetWeight(Segment->GetBoardlineWeight());
	return true;
}

bool LayoutConstraint_Boardline::SetConfigurationForSpecialSegment(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList)
{
	return true;
}

//=======================================================
//Function:计算i线束终点到j线束的距离作为计算权值的依据
//Author:高景一
//CreateTime:2022-12-31
//=======================================================
double LayoutConstraint_Boardline::CalculateDistanceToWeight(double CurYdistance)
{
	//可以考虑在这里面也使用sigmoid函数或者分母上用dij
	double DeltaY = 0.0;
	if (CurYdistance < -m_fDesiredDistance)  // d < -30
	{
		DeltaY = 0.0;
	}
	else if (CurYdistance < 0)				 // -30 < d < 0
	{
		DeltaY = (CurYdistance + m_fDesiredDistance) * m_fWeightForSoftConstraint;
	}
	else if (CurYdistance < 15)              // 0 < d < 15
	{
		DeltaY = CurYdistance * m_fWeightForHardConstraint + m_fDesiredDistance * m_fWeightForSoftConstraint;
	}
	else                                     // d > 15
	{
		DeltaY = 30.0;
	}
	return DeltaY;
}

//=======================================================
//Function:对高度做出调整
//Author:高景一
//CreateTime:2022-12-31
//=======================================================
double LayoutConstraint_Boardline::CalculateDeltaDistance(std::shared_ptr<CWireHarnessSegment>& pCurSegment)
{
	double DeltaY = 0.0;
	Vector2D Curvector;
	double this_point[2];
	pCurSegment->GetEndPoint(this_point);
	if (this_point[1] > 0)
	{
		//对上边界
		double Curdistance = this_point[1] - m_fMaxAllowedHeight;
		DeltaY -= CalculateDistanceToWeight(Curdistance);
	}
	else if (this_point[1] < 0)
	{
		//对下边界
		double Curdistance = this_point[1] + m_fMaxAllowedHeight;
		DeltaY += CalculateDistanceToWeight(-Curdistance);
	}
	return DeltaY;
}
