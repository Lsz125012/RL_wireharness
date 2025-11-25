#include"RectangleBox.h"
#include"Vector2D.h"
RectangleBox::RectangleBox()
{
	
	m_CoordinateToWireHarnessSegment = Point2D();
	m_fAngleToXAxis = 0.0;
	m_fRectangleBoxLengthX = 0.0;
	m_fRectangleBoxLengthY = 0.0;
}

RectangleBox::RectangleBox(Point2D CoordinateToWireHarnessSegment, double AngleToXAxis, double RectangleBoxLengthX, double RectangleBoxLengthY)
{
	m_CoordinateToWireHarnessSegment = CoordinateToWireHarnessSegment;
	m_fAngleToXAxis = AngleToXAxis;
	m_fRectangleBoxLengthX = RectangleBoxLengthX;
	m_fRectangleBoxLengthY = RectangleBoxLengthY;
}

RectangleBox::~RectangleBox()
{

}

Point2D RectangleBox::GetCoordinateToWireHarnessSegment()
{
	return m_CoordinateToWireHarnessSegment;
}

double RectangleBox::GetAngleToXAxis()
{
	return m_fAngleToXAxis;
}

double RectangleBox::GetRectangleBoxLengthX()
{
	return m_fRectangleBoxLengthX;
}

double RectangleBox::GetRectangleBoxLengthY()
{
	return m_fRectangleBoxLengthY;
}

vector<Point2D> RectangleBox::GetRectangleBoxPoints()
{
	return m_RectangleBoxPoints;
}
Point2D RectangleBox::GetCenterPoint()
{
	return m_CenterPoint;
}
void RectangleBox::SetCoordinateToWireHarnessSegment(Point2D CoordinateToWireHarnessSegment)
{
	m_CoordinateToWireHarnessSegment = CoordinateToWireHarnessSegment;
}

void RectangleBox::SetAngleToXAxis(double AngleToXAxis)
{
	m_fAngleToXAxis = AngleToXAxis;
}

void RectangleBox::SetRectangleBoxLengthX(double RectangleBoxLengthX)
{
	m_fRectangleBoxLengthX = RectangleBoxLengthX;
}

void RectangleBox::SetRectangleBoxLengthY(double RectangleBoxLengthY)
{
	m_fRectangleBoxLengthY = RectangleBoxLengthY;
}

//=======================================================
//Function:对矩形框旋转一个角度
//Author:陈绩
//CreateTime:2023-02-15
//=======================================================
void RectangleBox::RevolveByPoint(Point2D StartPoint, double ChangeAngle)
{
	m_RectangleBoxPoints.clear();
	Point2D Point1, Point2, Point3, Point4;
	Point2D  OriginPoint;
	OriginPoint.m_x = StartPoint.m_x + m_CoordinateToWireHarnessSegment.m_x - (m_fRectangleBoxLengthX / 2);
	OriginPoint.m_y = StartPoint.m_y + m_CoordinateToWireHarnessSegment.m_y - (m_fRectangleBoxLengthY / 2);
	Point1 = RevolvePoint(StartPoint, OriginPoint, (ChangeAngle + m_fAngleToXAxis));
	OriginPoint.m_x = StartPoint.m_x + m_CoordinateToWireHarnessSegment.m_x - (m_fRectangleBoxLengthX / 2);
	OriginPoint.m_y = StartPoint.m_y + m_CoordinateToWireHarnessSegment.m_y + (m_fRectangleBoxLengthY / 2);
	Point2 = RevolvePoint(StartPoint, OriginPoint, (ChangeAngle + m_fAngleToXAxis));
	OriginPoint.m_x = StartPoint.m_x + m_CoordinateToWireHarnessSegment.m_x + (m_fRectangleBoxLengthX / 2);
	OriginPoint.m_y = StartPoint.m_y + m_CoordinateToWireHarnessSegment.m_y + (m_fRectangleBoxLengthY / 2);
	Point3 = RevolvePoint(StartPoint, OriginPoint, (ChangeAngle + m_fAngleToXAxis));
	OriginPoint.m_x = StartPoint.m_x + m_CoordinateToWireHarnessSegment.m_x + (m_fRectangleBoxLengthX / 2);
	OriginPoint.m_y = StartPoint.m_y + m_CoordinateToWireHarnessSegment.m_y - (m_fRectangleBoxLengthY / 2);
	Point4 = RevolvePoint(StartPoint, OriginPoint, (ChangeAngle + m_fAngleToXAxis));
	m_fAngleToXAxis = m_fAngleToXAxis + ChangeAngle;
	if (m_nDirection == 1)//可旋转矩形
	{
		m_RectangleBoxPoints.push_back(Point1);
		m_RectangleBoxPoints.push_back(Point2);
		m_RectangleBoxPoints.push_back(Point3);
		m_RectangleBoxPoints.push_back(Point4);
		m_CenterPoint.m_x = (Point1.m_x + Point2.m_x + Point3.m_x + Point4.m_x) / 4;
		m_CenterPoint.m_y = (Point1.m_y + Point2.m_y + Point3.m_y + Point4.m_y) / 4;
		return;
	}
	else
	{
		m_CenterPoint.m_x = (Point1.m_x + Point2.m_x + Point3.m_x + Point4.m_x) / 4;
		m_CenterPoint.m_y = (Point1.m_y + Point2.m_y + Point3.m_y + Point4.m_y) / 4;
		Point1.m_x = m_CenterPoint.m_x - (m_fRectangleBoxLengthX / 2);
		Point1.m_y = m_CenterPoint.m_y - (m_fRectangleBoxLengthY / 2);
		Point2.m_x = m_CenterPoint.m_x - (m_fRectangleBoxLengthX / 2);
		Point2.m_y = m_CenterPoint.m_y + (m_fRectangleBoxLengthY / 2);
		Point3.m_x = m_CenterPoint.m_x + (m_fRectangleBoxLengthX / 2);
		Point3.m_y = m_CenterPoint.m_y + (m_fRectangleBoxLengthY / 2);
		Point4.m_x = m_CenterPoint.m_x + (m_fRectangleBoxLengthX / 2);
		Point4.m_y = m_CenterPoint.m_y - (m_fRectangleBoxLengthY / 2);
		m_RectangleBoxPoints.push_back(Point1);
		m_RectangleBoxPoints.push_back(Point2);
		m_RectangleBoxPoints.push_back(Point3);
		m_RectangleBoxPoints.push_back(Point4);
		return;
	}
}
//=======================================================
//Function:通过计算矩形旋转中心的绝对坐标，得到相对于线束的相对坐标
//Author:陈绩
//CreateTime:2023-06-17
//=======================================================
Point2D RectangleBox::GetOppositePoint2D(Point2D X_axleStart, Point2D X_axleEnd, Point2D absolutePoint)
{
	Vector2D vector2D;
	vector2D.SetXY(X_axleEnd.m_x - X_axleStart.m_x, X_axleEnd.m_y - X_axleStart.m_y);
	Point2D  OppositePoint;
	OppositePoint.m_x = (absolutePoint.m_x - X_axleStart.m_x)*vector2D.X()/vector2D.length()
		+ (absolutePoint.m_y - X_axleStart.m_y)*vector2D.Y() / vector2D.length();
	OppositePoint.m_y = (absolutePoint.m_x - X_axleStart.m_x)*vector2D.Y() / vector2D.length()
		- (absolutePoint.m_y - X_axleStart.m_y)*vector2D.X() / vector2D.length();
	return OppositePoint;
}
//=======================================================
//Function:通过计算矩形旋转中心的绝对坐标，得到矩阵关于世界坐标系的四个的的坐标
//Author:陈绩
//CreateTime:2023-02-15
//=======================================================
void RectangleBox::UpDateExtraData(Point2D StartPoint, double fAngleToXAxis)
{
	m_RectangleBoxPoints.clear();
	Point2D Point1, Point2, Point3, Point4;
	Point2D  OriginPoint;
	OriginPoint.m_x = StartPoint.m_x + m_CoordinateToWireHarnessSegment.m_x - (m_fRectangleBoxLengthX / 2);
	OriginPoint.m_y = StartPoint.m_y + m_CoordinateToWireHarnessSegment.m_y - (m_fRectangleBoxLengthY / 2);
	Point1 = RevolvePoint(StartPoint, OriginPoint, fAngleToXAxis);
	OriginPoint.m_x = StartPoint.m_x + m_CoordinateToWireHarnessSegment.m_x - (m_fRectangleBoxLengthX / 2);
	OriginPoint.m_y = StartPoint.m_y + m_CoordinateToWireHarnessSegment.m_y + (m_fRectangleBoxLengthY / 2);
	Point2 = RevolvePoint(StartPoint, OriginPoint, fAngleToXAxis);
	OriginPoint.m_x = StartPoint.m_x + m_CoordinateToWireHarnessSegment.m_x + (m_fRectangleBoxLengthX / 2);
	OriginPoint.m_y = StartPoint.m_y + m_CoordinateToWireHarnessSegment.m_y + (m_fRectangleBoxLengthY / 2);
	Point3 = RevolvePoint(StartPoint, OriginPoint, fAngleToXAxis);
	OriginPoint.m_x = StartPoint.m_x + m_CoordinateToWireHarnessSegment.m_x + (m_fRectangleBoxLengthX / 2);
	OriginPoint.m_y = StartPoint.m_y + m_CoordinateToWireHarnessSegment.m_y - (m_fRectangleBoxLengthY / 2);
	Point4 = RevolvePoint(StartPoint, OriginPoint, fAngleToXAxis);
	m_fAngleToXAxis = fAngleToXAxis ;
	if (m_nDirection==1)//可旋转矩形
	{
		m_RectangleBoxPoints.push_back(Point1);
		m_RectangleBoxPoints.push_back(Point2);
		m_RectangleBoxPoints.push_back(Point3);
		m_RectangleBoxPoints.push_back(Point4);
		m_CenterPoint.m_x = (Point1.m_x + Point2.m_x + Point3.m_x + Point4.m_x) / 4;
		m_CenterPoint.m_y = (Point1.m_y + Point2.m_y + Point3.m_y + Point4.m_y) / 4;
		return;
	}
	else
	{
		m_CenterPoint.m_x = (Point1.m_x + Point2.m_x + Point3.m_x + Point4.m_x) / 4;
		m_CenterPoint.m_y = (Point1.m_y + Point2.m_y + Point3.m_y + Point4.m_y) / 4;
		Point1.m_x = m_CenterPoint.m_x - (m_fRectangleBoxLengthX / 2);
		Point1.m_y = m_CenterPoint.m_y - (m_fRectangleBoxLengthY / 2);
		Point2.m_x = m_CenterPoint.m_x - (m_fRectangleBoxLengthX / 2);
		Point2.m_y = m_CenterPoint.m_y + (m_fRectangleBoxLengthY / 2);
		Point3.m_x = m_CenterPoint.m_x + (m_fRectangleBoxLengthX / 2);
		Point3.m_y = m_CenterPoint.m_y + (m_fRectangleBoxLengthY / 2);
		Point4.m_x = m_CenterPoint.m_x + (m_fRectangleBoxLengthX / 2);
		Point4.m_y = m_CenterPoint.m_y - (m_fRectangleBoxLengthY / 2);
		m_RectangleBoxPoints.push_back(Point1);
		m_RectangleBoxPoints.push_back(Point2);
		m_RectangleBoxPoints.push_back(Point3);
		m_RectangleBoxPoints.push_back(Point4);
		return;
	}

}
//=======================================================
//Function:得到一个点以另一个点旋转一定角度之后的坐标
//         在平面坐标上，任意点P(x1,y1)，绕一个坐标点Q(x2,y2)旋转θ角度后,新的坐标设为(x, y)的计算公式：
//         x= (x1 - x2)* cos(θ) - (y1 - y2)* sin(θ) + x2 ;y = (x1 - x2)* sin(θ) + (y1 - y2)* cos(θ) + y2;
//Author:陈绩
//CreateTime:2023-02-08
//=======================================================
Point2D RectangleBox::RevolvePoint(Point2D BasePoint, Point2D OriginPoint, double angle)
{
	Point2D res;
	double x = (OriginPoint.m_x - BasePoint.m_x)*cos(angle) - (OriginPoint.m_y - BasePoint.m_y)*sin(angle) + BasePoint.m_x;
	double y = (OriginPoint.m_x - BasePoint.m_x)*sin(angle) + (OriginPoint.m_y - BasePoint.m_y)*cos(angle) + BasePoint.m_y;
	res.m_x = x;
	res.m_y = y;
	return res;
}
