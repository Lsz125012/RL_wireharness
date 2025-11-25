#pragma once
#include <iostream>
#include<vector>
#include"Point2D.h"
using namespace std;

#define PI 3.1415926

class RectangleBox
{
public:
	RectangleBox();
	RectangleBox(Point2D CoordinateToWireHarnessSegment, double AngleToXAxis, double RectangleBoxLengthX, double RectangleBoxLengthY);
	~RectangleBox();
public:
	Point2D GetCoordinateToWireHarnessSegment();
	double GetAngleToXAxis();
	double GetRectangleBoxLengthX();
	double GetRectangleBoxLengthY();
	vector<Point2D> GetRectangleBoxPoints();
	Point2D GetCenterPoint();
	void SetCoordinateToWireHarnessSegment(Point2D CoordinateToWireHarnessSegment);
	void SetAngleToXAxis(double AngleToXAxis);
	void SetRectangleBoxLengthX(double RectangleBoxLengthX);
	void SetRectangleBoxLengthY(double RectangleBoxLengthY);
	void UpDateExtraData(Point2D StartPoint, double m_fAngleToXAxis); //依据相对坐标系的角度,刷新数据；
	Point2D RevolvePoint(Point2D BasePoint, Point2D OriginPoint, double angle);//得到一个点以另一个点旋转一定角度之后的坐标
	void RevolveByPoint(Point2D StartPoint, double ChangeAngle);
	//得到相对坐标
	Point2D GetOppositePoint2D(Point2D X_axleStart, Point2D X_axleEnd,Point2D absolutePoint);
public:
	bool m_Status = true;//矩形框插入与否判断，true插入成功，false插入失败
	bool m_Attribute;//点标注为false,边标注为true
	int  m_nNode1,  m_nNode2;//所属线束的Cnode下标，点标注只有一个点所以只用m_nNode1
	int  m_nAdjustType;//表示标识框可进行的调整，数值包括“0，1，2"
	int  m_nDirection;//Direction表示标识框的方向，数值包括“1，2”。1表示框的长度方向沿线束，2表示框的长度方向沿X轴
private:
	Point2D m_CoordinateToWireHarnessSegment;//使用相对坐标,坐标是线束的旋转中心也就是矩形的几何中心(线束为x轴正方向，线束起点视为（0，0）
	double m_fRectangleBoxLengthX;//x轴方向的长度
	double m_fRectangleBoxLengthY;//y轴方向的长度
	double m_fAngleToXAxis;//矩形相对于于坐标系x轴的角度[0,360]
private:
	//辅助变量方便矩阵于线束之间相交计算
	vector<Point2D> m_RectangleBoxPoints;//矩阵顺时针的四个点
	Point2D m_CenterPoint;//旋转中心的绝对坐标
};