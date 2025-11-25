#include "LayoutConstraint_Distance.h"

LayoutConstraint_Distance::LayoutConstraint_Distance()
{
	m_fMinAllowedDist = 30.0;
	m_fDesiredDist = 50.0;
	m_fWeightForHardConstraint = 0.6;
	m_fWeightForSoftConstraint = 0.1;

	SetWeight(1.0);
}

bool LayoutConstraint_Distance::InitConfiguration(Json::Value root)
{
	m_fMinAllowedDist = root["Distance"]["m_fMinAllowedDist"].asDouble();
	m_fDesiredDist = root["Distance"]["m_fDesiredDist"].asDouble();
	m_fWeightForHardConstraint = root["Distance"]["m_fWeightForHardConstraint"].asDouble();
	m_fWeightForSoftConstraint = root["Distance"]["m_fWeightForSoftConstraint"].asDouble();
	SetWeight(root["Distance"]["m_FDistanceWeight"].asDouble());
	return true;
}

//=======================================================
//Function:计算当前约束（distance约束）下需要移动的矢量和
//Author:罗月童
//CreateTime:2022-12-19
//=======================================================
bool LayoutConstraint_Distance::CalculateMoveVector2D(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList)
{
	SetConfigurationForSpecialSegment(nIndex, nJndex, SegmentList);
	if (nIndex < 0 || nIndex >= SegmentList.size() || nJndex < 0 || nJndex >= SegmentList.size())
	{
		return false;
	}

	if (SpecialSituationHandling(nIndex, nJndex, SegmentList))
	{
		m_MoveVector2D.SetXY(0.0, 0.0);
		return true;
	}

	Vector2D distVector_I2J, distVector_J2I;
	Vector2D distVector2D_tmp;
	distVector_I2J = CaculateOneMoveVector2DComponent(SegmentList[nIndex], SegmentList[nJndex]);
	distVector_J2I = CaculateOneMoveVector2DComponent(SegmentList[nJndex], SegmentList[nIndex]);

	//兄弟线束段配对，并且他们都是非冻结线束段时,新距离计算逻辑取消
	if (SegmentList[nIndex]->GetParent() == SegmentList[nJndex]->GetParent() && SegmentList[nIndex]->m_bfrozen == false && SegmentList[nJndex]->m_bfrozen == false)
	{
		distVector2D_tmp = CalculateMoveVector2D(distVector_I2J, SegmentList[nIndex]);
		LayoutConstraint::CalibrateMoveVector2D(SegmentList[nIndex], distVector2D_tmp);
		m_MoveVector2D = distVector2D_tmp;
		return true;
	}

	//新距离计算：i到j的距离 = min{i终点到j的垂直距离,j终点到i的垂直距离}
	if (distVector_J2I > distVector_I2J)
	{
		distVector2D_tmp = CalculateMoveVector2D(distVector_I2J, SegmentList[nIndex]);
		LayoutConstraint::CalibrateMoveVector2D(SegmentList[nIndex], distVector2D_tmp);
	}
	else
	{
		distVector2D_tmp = 0.3 * CalculateMoveVector2D(distVector_J2I, SegmentList[nJndex]);
		distVector2D_tmp.SetXY(-distVector2D_tmp.X(), -distVector2D_tmp.Y());    //取负号反向
		LayoutConstraint::CalibrateMoveVector2D(SegmentList[nJndex], distVector2D_tmp);
	}
	m_MoveVector2D = distVector2D_tmp;
	return true;
}
//===============================================
//Function:设置当前线束对于距离约束的参数
//Author:陈绩
//CreateTime:2023-04-19
//===============================================
bool LayoutConstraint_Distance::SetConfiguration(const WireHarnessSegmentPointer& Segment)
{
	m_fMinAllowedDist = Segment->GetMinAllowedDist();
	m_fDesiredDist = Segment->GetDesireDist();
	SetWeight(Segment->GetDistanceWeight());
	return true;
}
bool LayoutConstraint_Distance::SetConfigurationForSpecialSegment(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList)
{
	WireHarnessSegmentPointer I_Segment = SegmentList[nIndex];
	if ((I_Segment->m_SpecialListSegmentList).find(nJndex) != (I_Segment->m_SpecialListSegmentList).end())
	{
		SpecialListConfiguration *specialConfig = (I_Segment->m_SpecialListSegmentList)[nJndex];
		m_fDesiredDist = specialConfig->m_fDesiredDist;
		m_fMinAllowedDist = specialConfig->m_fMinAllowedDist;
	}
	return true;
}
//===============================================
//Function:特殊情况下不计算调整矢量（直接设置为0）
//Author:罗睿明
//CreateTime:2023-02-02
//===============================================
bool LayoutConstraint_Distance::SpecialSituationHandling(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList)
{
	//①父子线束间不考虑距离，避免子线束长度<50计算错误的情况
	if (SegmentList[nIndex]->GetParent() == SegmentList[nJndex] || SegmentList[nJndex]->GetParent() == SegmentList[nIndex])
	{
		return true;
	}
	//②同一块负线板线束不考虑与彼此的距离矢量
	if (SegmentList[nIndex]->m_nNegativePlateNum == SegmentList[nJndex]->m_nNegativePlateNum && SegmentList[nIndex]->m_nNegativePlateNum >= 0)
	{
		return true;
	}
	return false;
}

//===========================================
//Function:计算单个距离矢量(斥力矢量)
//Author:罗睿明
//CreateTime:2022-12-27
//===========================================
Vector2D LayoutConstraint_Distance::CaculateOneMoveVector2DComponent(WireHarnessSegmentPointer I_Segment, WireHarnessSegmentPointer J_Segment)
{
	Vector2D OneVector;
	double i_end[2], j_start[2], j_end[2];
	I_Segment->GetEndPoint(i_end);
	J_Segment->GetStartPoint(j_start);
	J_Segment->GetEndPoint(j_end);
	Point2D A, P, B, C;
	A.m_x = j_start[0]; A.m_y = j_start[1];
	B.m_x = j_end[0];   B.m_y = j_end[1];
	P.m_x = i_end[0];   P.m_y = i_end[1];

	double ab = sqrt(pow((B.m_x - A.m_x), 2) + pow((B.m_y - A.m_y), 2)); // |AB|长度
	double r = 0;
	r = ((P.m_x - A.m_x) * (B.m_x - A.m_x) + (P.m_y - A.m_y) * (B.m_y - A.m_y)) / pow(ab, 2);
	if (r >= 1)     //向量BP
	{
		OneVector.SetXY(P.m_x - B.m_x, P.m_y - B.m_y);
	}
	else if (r <= 0)//向量AP
	{
		OneVector.SetXY(P.m_x - A.m_x, P.m_y - A.m_y);
	}
	else            //向量CP(PC为P到AB垂线)                 
	{
		C.m_x = A.m_x + r * (B.m_x - A.m_x);
		C.m_y = A.m_y + r * (B.m_y - A.m_y);
		OneVector.SetXY(P.m_x - C.m_x, P.m_y - C.m_y);
	}
	return OneVector;
}

//==============================================================
//Function:利用矢量距离大小计算矢量权重并将权重作为长度赋给矢量
//Author:罗睿明
//CreateTime:2022-12-29
//==============================================================
Vector2D LayoutConstraint_Distance::CalculateMoveVector2D(Vector2D& DistVector2D, WireHarnessSegmentPointer pSegment)
{
	double fLengthOfMoveVector = 1.0;
	double fLengthOfDistVector = DistVector2D.length();

	//处理短线束需要放宽约束值
	double fMinAllowedDist = min(m_fMinAllowedDist, pSegment->GetLength() * tan(PI / 6));
	double fDesiredDist = 5.0 / 3.0 * fMinAllowedDist;

	if (fLengthOfDistVector > fDesiredDist)         //(50,+∞)
	{
		fLengthOfMoveVector = 0.0;
	}
	else if (fLengthOfDistVector > fMinAllowedDist) //(30,50]
	{
		fLengthOfMoveVector = (fDesiredDist - fLengthOfDistVector) * m_fWeightForSoftConstraint;
	}
	else if (fLengthOfDistVector > 1.0e-5)          //(0,30]
	{
		fLengthOfMoveVector = (fMinAllowedDist - fLengthOfDistVector) * m_fWeightForHardConstraint +
			(fDesiredDist - fMinAllowedDist) * m_fWeightForSoftConstraint;
	}
	else
	{
		fLengthOfMoveVector = 0.0;
	}
	Vector2D moveVector2D = DistVector2D;
	moveVector2D.SetLength(fLengthOfMoveVector);
	return moveVector2D;
}