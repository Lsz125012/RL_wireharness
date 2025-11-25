#pragma once
#include "LayoutConstraint.h"

class LayoutConstraint_Crossing :public LayoutConstraint
{
public:
	LayoutConstraint_Crossing();
public:
	virtual bool InitConfiguration(Json::Value root);
	virtual bool CalculateMoveVector2D(int  nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList);
	virtual bool SetConfiguration(const WireHarnessSegmentPointer& Segment);
	virtual bool SetConfigurationForSpecialSegment(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList);
private:
	double GetCross(Point2D p, Point2D p1, Point2D p2);
	Point2D LineCrossPoint(const WireHarnessSegmentPointer& I_Segment1, const WireHarnessSegmentPointer& J_Segment2);
	bool LineCrossJudge(const WireHarnessSegmentPointer& I_Segment1, const WireHarnessSegmentPointer& J_Segment2);
	Vector2D CalculateVector2D(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointer& J_Segment, int nIndex, int nJndex);
	Vector2D CalcuateAngleBias(const WireHarnessSegmentPointer& I_Segment1, const WireHarnessSegmentPointer& J_Segment2, Point2D& newEnd);
	Vector2D CalcuateAngleBiasForOneDirection(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointer& J_Segment, bool direction, Point2D &newEndP);
	vector<Point2D> CalcuateAngleBiasEndPoints(const WireHarnessSegmentPointer& I_Segment1, const WireHarnessSegmentPointer& J_Segment2);
	pair<Point2D, Point2D> CalculateCrossPoint(Point2D startPos, Point2D endPos, Point2D agvPos, double len);
	bool JudgeMoveDirectionVector2D(Vector2D& newVector2D, Vector2D& oldVector2D);
	bool CalculateVector2DBiasList(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointerList& SegmentList, int nIndex);
	bool JudegBreakThroughTime(int nIndex);
private:
	int      m_ICrossNumber;  //当前线束相交的交点数
	Vector2D m_fVector2DBias; //依据两根交叉线束得到偏移向量
	//当前线束与所有线束的交点的偏移量数组(区分旋转的两个方向)
	vector<Vector2D> m_fVector2DBiasList_side1;
	vector<Vector2D> m_fVector2DBiasList_side2;
	int m_IBreakThroughTime;//转向次数临界点
	map<int, pair<bool, int>> m_Vector2DBiasList_sideCount;//记录当前线束上一次旋转的方向和沿着这个方向旋转的次数
};

