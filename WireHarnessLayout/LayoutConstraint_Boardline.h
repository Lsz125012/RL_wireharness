#pragma once
#include "LayoutConstraint.h"
class LayoutConstraint_Boardline : public LayoutConstraint
{
public:
	LayoutConstraint_Boardline();
public:
	virtual bool InitConfiguration(Json::Value root);
	virtual bool CalculateMoveVector2D(int  nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList);
	virtual bool SetConfiguration(const WireHarnessSegmentPointer& Segment);
	virtual bool SetConfigurationForSpecialSegment(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList);

	//Delta距离的最新计算方式12.14
private:
	double CalculateDeltaDistance(std::shared_ptr<CWireHarnessSegment>& pCurSegment);
	double CalculateDistanceToWeight(double y_distance);
public:
	double m_fBoardWidth;
	//新约束12.14
	double m_fMaxAllowedHeight;          //允许出现的最大高度；(Hard Constraint):
	double m_fMinAllowedHeight;          //允许出现的最小高度；(Hard Constraint):
	double m_fDesiredDistance;			//期望距离
	double m_fWeightForHardConstraint;  //硬约束的权重；
	double m_fWeightForSoftConstraint;  //软约束的权重；
};



