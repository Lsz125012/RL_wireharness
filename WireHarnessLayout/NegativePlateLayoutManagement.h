#pragma once
#include <vector>
#include <memory>
#include "WireHarnessSegment.h"
#include "Vector2D.h"
#include "LayoutConstraint.h"
#include "globalfunctions.h"
#include "LayoutManagement.h"
using namespace std;

class CNegativePlateLayoutManagement
{
public:
	CNegativePlateLayoutManagement();
	~CNegativePlateLayoutManagement();

public://公有函数
	bool NegativePlateLayout(WireHarnessSegmentPointer pRoot);
	bool HandleAllRectangleInsideCross();

public://公有变量


private://私有函数
	bool InitNegativePlate(WireHarnessSegmentPointer pRoot);
	bool PerformNegativePlate();
	bool ChooseNegativePlateRootSegments(WireHarnessSegmentPointer pRoot);
	bool NumberAllNegativePlateSegments();
	bool NumberThisNegativePlateSegments(WireHarnessSegmentPointer pCurNegativePlateRoot, int nIndex);
	bool FreezeMainHarnessSegment();
	bool FreezeThisMainHarnessSegment(WireHarnessSegmentPointer pCurNegativePlateRoot);
	bool PreAdjustAccordingToAngle();
	bool SetSubsequentAngles(WireHarnessSegmentPointer pRoot);
	bool SetAllChildrenAngles(WireHarnessSegmentPointer pSegment);
	bool FreezeAllNegativePlate();
	bool HandleLine2RectangleCross();
	bool JudgeIfNeedReLayout(WireHarnessSegmentPointerList SegmentList_up, WireHarnessSegmentPointerList SegmentList_down, WireHarnessSegmentPointerList SegmentList_middle, double fMinMainHarnessSegmentLength, double fMaxWidth);
	bool ReLayoutRectangle(WireHarnessSegmentPointerList& SegmentList_OneSide, WireHarnessSegmentPointerList SegmentList_middle);
	bool DivideNegativePlateSegments2ThreeParts(WireHarnessSegmentPointer pCurNegativePlateRoot, WireHarnessSegmentPointerList& SegmentList_up, WireHarnessSegmentPointerList& SegmentList_down, WireHarnessSegmentPointerList& SegmentList_middle);

private://私有变量
	WireHarnessSegmentPointerList m_pNearestSuperiorSegmentList;  //每组负线板的根线束组成的列表（分组）；
	WireHarnessSegmentPointerList m_NegativePlateSegmentList;     //所有负线板线束段的列表（冗余数据，便于操作）；

};

