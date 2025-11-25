#pragma once
#include "LayoutConstraint.h"
#include <cmath>
class LayoutConstraint_Distance : public LayoutConstraint
{
public:
	LayoutConstraint_Distance();
public:
	virtual bool InitConfiguration(Json::Value root);
	virtual bool CalculateMoveVector2D(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList) ;
	virtual bool SetConfiguration(const WireHarnessSegmentPointer& Segment);
	virtual bool SetConfigurationForSpecialSegment(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList);
private:
	Vector2D CalculateMoveVector2D(Vector2D& DistVector2D, WireHarnessSegmentPointer pSegment);
	Vector2D CaculateOneMoveVector2DComponent(WireHarnessSegmentPointer I_Segment, WireHarnessSegmentPointer J_Segment);
	bool     SpecialSituationHandling(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList);

private:
	double m_fMinAllowedDist;
	double m_fDesiredDist;              //小于m_fMaxAllowedAngle，在条件允许的情况下，调整到这个角度；(SoftConstraint)
	double m_fWeightForHardConstraint;  //硬约束的权重；
	double m_fWeightForSoftConstraint;  //软约束的权重；

};
