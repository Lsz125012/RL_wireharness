#pragma once
#include "LayoutConstraint.h"
#include"Point2D.h"
#include"RectangleBox.h"
class LayoutConstraint_Rectangle : public LayoutConstraint
{
public:
	LayoutConstraint_Rectangle();
public:
	virtual bool InitConfiguration(Json::Value root);
	virtual bool CalculateMoveVector2D(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList);
	virtual bool SetConfiguration(const WireHarnessSegmentPointer& Segment);
	virtual bool SetConfigurationForSpecialSegment(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList);
public:
	bool LineCrossJudge(Point2D i_start, Point2D i_end, Point2D j_start, Point2D j_end);
	bool LineCrossRectangleJudge(RectangleBox I_Rectangle, Point2D i_start, Point2D i_end);//判断矩形是否和线段交叉
	bool RectanglesCrossJudge(RectangleBox I_Rectangle, RectangleBox J_Rectangle);         //判断矩形是否相交
	bool JudgeMoveDirectionVector2D(Vector2D& newVector2D, Vector2D& oldVector2D);         //判断旋转方向是顺时针还是逆时针
	bool RectangleInRectangle(RectangleBox I_Rectangle, RectangleBox J_Rectangle);         //判断一个矩阵是否在另一个矩形内部
	bool Point2DInRectangleJudge(RectangleBox I_Rectangle, Point2D p);                     //判断点是否在矩形内部
	bool LineInRectangleJudge(RectangleBox I_Rectangle, Point2D i_start, Point2D i_end);   //判断一条线段是否在矩形内部
	bool JudgeTriangle(double a, double b, double c);                                      //判断三条边是否可以构成三角形
	bool CalculateAngleByPointsInTriangle(Point2D point1, Point2D point2, Point2D point3, double &angle1, double &angle2, double &angle3);//依据三角形的三个点的坐标得到三角形的角度
	int  LineCrossRectangleNum(RectangleBox I_Rectangle, Point2D i_start, Point2D i_end);  //得到矩形和线束交叉的交点数量[0,2]
	pair<Point2D, Point2D> CalculateCrossPoint(Point2D startPos, Point2D endPos, Point2D agvPos, double len);
	vector<Point2D> CalcuatePrestorePoints(Point2D I_startP, Point2D I_endP, Point2D J_startP, Point2D J_endP);
	double GetCross(Point2D p, Point2D p1, Point2D p2);                                    //得到两个线段的叉积p1 p2| X |p1 p|
	Point2D RevolvePoint(Point2D BasePoint, Point2D OriginPoint, double angle);            //得到一个点以另一个点旋转一定角度之后的坐标
	Point2D LineCrossPoint(Point2D i_start, Point2D i_end, Point2D j_start, Point2D j_end);
public:
	double CalculateAngleForRectanglesCross(const WireHarnessSegmentPointer& I_Segment, int i, const WireHarnessSegmentPointer& J_Segment, int j, double everyTimestepAngle);
	double CalculateAngleForRectangleCrossLine(const WireHarnessSegmentPointer& I_Segment, int i, const WireHarnessSegmentPointer& J_Segment, double everyTimestepAngle);
	double CalculateAngleForLineCrossRectangle(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointer& J_Segment, int j, double everyTimestepAngle);
	double CalculateBetterAngle(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointerList& SegmentList);
	bool   CalculateAngleBiasList(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointerList& SegmentList);
	bool   LinesRelationJudge(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointer& J_Segment);
	bool   CalculateAngleForLines(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointer& J_Segment);
	bool   JudgeRectangleAllCross(WireHarnessSegmentPointerList& SegmentList, const WireHarnessSegmentPointer& I_Segment, RectangleBox *I_Rectangle);
	Vector2D TranslateAngleToVector2D(const WireHarnessSegmentPointer& I_Segment, double resAngle);
private:
	int      m_ICrossNumber;            //当前线束相交的交点数(包含线束和矩形和该线束的矩形的和其他矩形和线束相交情况)
	//当前线束与所有线束的交点的偏移量数组(区分旋转的两个方向)
	vector<double> m_fAngleBiasList_side1;
	vector<double> m_fAngleBiasList_side2;
};

