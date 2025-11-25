#pragma once
#include "Vector2D.h"
#include "Point2D.h"
#include "WireHarnessSegment.h"
#include <cmath>
#include<algorithm>
namespace MoveWireHarnessSegement
{
	bool Move(WireHarnessSegmentPointer& pSegment, WireHarnessSegmentPointerList& segmentList, Vector2D MovementVector2D, double alpha);
	//定义相关子函数；
	bool MoveWithoutCross(WireHarnessSegmentPointer& pSegment, WireHarnessSegmentPointerList& segmentList, Vector2D MovementVector2D, double alpha,int MaxBackTime);
	bool InitMarkAccordingToCross(WireHarnessSegmentPointerList& segmentList);
	int  GetCrossCount(WireHarnessSegmentPointerList& segmentList);
	void RestoreWireHarnessTree(WireHarnessSegmentPointerList& segmentList, vector<double>& angleList);
	void BackupWireHarnessTree(WireHarnessSegmentPointerList& segmentList, vector<double>& angleList);
	bool LineCrossJudge(const WireHarnessSegmentPointer& I_Segment1, const WireHarnessSegmentPointer& J_Segment2);
	bool MarkAccordingToCross(WireHarnessSegmentPointerList& segmentList);
	bool MoveEndPoint(WireHarnessSegmentPointer& pSegment, WireHarnessSegmentPointerList& segmentList, double newEndPtIndicator[], vector<Point2D> OldEndPositionArray, int nIndex);
	bool MoveStartPoint(WireHarnessSegmentPointer& pSegment, WireHarnessSegmentPointerList& segmentList, double newStartPt[], vector<Point2D> OldEndPositionArray, int nIndex);
	bool CalculateAngleByGivenEndPt(WireHarnessSegmentPointer& pSegment, double  newEndPt[], double& newAngle, double oldEndPt[]);
	bool CalculateEndPtByGivenStartPt(WireHarnessSegmentPointer& pSegment, double  newStartPt[], double newEndPt[]);
	bool PreStore(vector<Point2D>& OldEndPositionArray, WireHarnessSegmentPointerList segmentList);
	double CalculateAngleAOB(double PtA[2], double PtO[2], double PtB[2]);
	bool new_MoveWireHarnessSegementEndPoint(WireHarnessSegmentPointer& pSegment, double x, double y, double alpha, WireHarnessSegmentPointerList& segmentList);
	bool old_MoveWireHarnessSegementEndPoint(WireHarnessSegmentPointer& pSegment, double x, double y, WireHarnessSegmentPointerList& segmentList);  //现在的Move代码；
}
