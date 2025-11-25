#pragma once
#include "LayoutConstraint.h"
class LayoutConstraint_Angle : public LayoutConstraint
{
public:
	LayoutConstraint_Angle();
public:
	virtual bool InitConfiguration(Json::Value root);
	virtual bool CalculateMoveVector2D(int  nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList);
	virtual bool SetConfiguration(const WireHarnessSegmentPointer& Segment);
	virtual bool SetConfigurationForSpecialSegment(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList);
//Delta角的最新计算方式12.14
private:
	double CalculateDeltaTheta(std::shared_ptr<CWireHarnessSegment>& pCurSegment);
public:
	//新约束12.14
	double m_fMaxAllowedAngle;          //允许出现的最大角度；(Hard Constraint):
	double m_fDesiredAngle;             //小于m_fMaxAllowedAngle，在条件允许的情况下，调整到这个角度；(SoftConstraint)
	double m_fAngleScaling;             //用于缩放sigmod函数；
	double m_fWeightForHardConstraint;  //硬约束的权重；
	double m_fWeightForSoftConstraint;  //软约束的权重；
};

