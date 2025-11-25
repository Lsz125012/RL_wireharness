#include "LayoutConstraint_Rectangle.h"

LayoutConstraint_Rectangle::LayoutConstraint_Rectangle()
{
	m_ICrossNumber = 0;
	m_fAngleBiasList_side1.clear();
	m_fAngleBiasList_side2.clear();
	SetWeight(0.2);
}

bool LayoutConstraint_Rectangle::InitConfiguration(Json::Value root)
{
	m_ICrossNumber = 0;
	m_fAngleBiasList_side1.clear();
	m_fAngleBiasList_side2.clear();
	SetWeight(0.2);
	return true;
}

//=======================================================
//Function:计算当前约束（distance约束）下需要移动的矢量和
//Author:罗月童
//CreateTime:2022-12-19
//=======================================================
bool LayoutConstraint_Rectangle::CalculateMoveVector2D(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList)
{
	SetConfigurationForSpecialSegment(nIndex, nJndex,  SegmentList);
	if (nIndex < 0 || nIndex >= SegmentList.size())
	{
		return false;
	}
	Json::Value root;
	Vector2D moveVector2D;
	double resAngle;
	WireHarnessSegmentPointer I_Segment = SegmentList[nIndex];
	WireHarnessSegmentPointer J_Segment = SegmentList[nJndex];
	bool rectangleCross = LinesRelationJudge(I_Segment, J_Segment);//判断两个线束在矩阵约束中是否有需要调整的需求
	if (rectangleCross)
	{
		CalculateAngleForLines(I_Segment, J_Segment);//计算两个线束中I_Segment关于J_Segment需要调整的角度
		resAngle = CalculateBetterAngle(I_Segment, SegmentList);
		moveVector2D = TranslateAngleToVector2D(I_Segment, resAngle);
		m_MoveVector2D.SetXY(moveVector2D.X(), moveVector2D.Y());
		InitConfiguration(root);
		return true;
	}
	else 
	{
		m_MoveVector2D.SetXY(0.0, 0.0);
		InitConfiguration(root);
		return true;
	}
}
bool LayoutConstraint_Rectangle::SetConfiguration(const WireHarnessSegmentPointer& Segment)
{
	return true;
}
bool LayoutConstraint_Rectangle::SetConfigurationForSpecialSegment(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList)
{
	return true;
}
//=======================================================
//Function:判断两个线段是否交叉
//Author:陈绩
//CreateTime:2023-02-04
//=======================================================
bool LayoutConstraint_Rectangle::LineCrossJudge(Point2D i_start, Point2D i_end, Point2D j_start, Point2D j_end)
{
	if (max(i_start.m_x, i_end.m_x) < min(j_start.m_x, j_end.m_x) || max(j_start.m_x, j_end.m_x) < min(i_start.m_x, i_end.m_x) ||
		max(i_start.m_y, i_end.m_y) < min(j_start.m_y, j_end.m_y) || max(j_start.m_y, j_end.m_y) < min(i_start.m_y, i_end.m_y))
	{
		return false;
	}
	if ((((i_start.m_x - j_start.m_x) * (j_end.m_y - j_start.m_y) - (i_start.m_y - j_start.m_y) * (j_end.m_x - j_start.m_x)) *
		((i_end.m_x - j_start.m_x) * (j_end.m_y - j_start.m_y) - (i_end.m_y - j_start.m_y) * (j_end.m_x - j_start.m_x))) > 1.0e-5 ||
		(((j_start.m_x - i_start.m_x) * (i_end.m_y - i_start.m_y) - (j_start.m_y - i_start.m_y) * (i_end.m_x - i_start.m_x)) *
		((j_end.m_x - i_start.m_x) * (i_end.m_y - i_start.m_y) - (j_end.m_y - i_start.m_y) * (i_end.m_x - i_start.m_x))) > 1.0e-5)
	{
		return false;
	}
	return true;
}

//=======================================================
//Function:得到Point2D两个线束的交点
//Author:陈绩
//CreateTime:2023-02-04
//=======================================================
Point2D LayoutConstraint_Rectangle::LineCrossPoint(Point2D i_start, Point2D i_end, Point2D j_start, Point2D j_end)
{
	Point2D res(0.0, 0.0);
	Point2D A, B, C, D;
	A.m_x = i_start.m_x; A.m_y = i_start.m_y;
	B.m_x = i_end.m_x;   B.m_y = i_end.m_y;
	C.m_x = j_start.m_x; C.m_y = j_start.m_y;
	D.m_x = j_end.m_x;   D.m_y = j_end.m_y;
	double tmpLeft, tmpRight;
	tmpLeft = (D.m_x - C.m_x) * (A.m_y - B.m_y) - (B.m_x - A.m_x) * (C.m_y - D.m_y);
	tmpRight = (A.m_y - C.m_y) * (B.m_x - A.m_x) * (D.m_x - C.m_x) + C.m_x * (D.m_y - C.m_y) * (B.m_x - A.m_x) - A.m_x * (B.m_y - A.m_y) * (D.m_x - C.m_x);

	double x = ((double)tmpRight / (double)tmpLeft);

	tmpLeft = (A.m_x - B.m_x) * (D.m_y - C.m_y) - (B.m_y - A.m_y) * (C.m_x - D.m_x);
	tmpRight = B.m_y * (A.m_x - B.m_x) * (D.m_y - C.m_y) + (D.m_x - B.m_x) * (D.m_y - C.m_y) * (A.m_y - B.m_y) - D.m_y * (C.m_x - D.m_x) * (B.m_y - A.m_y);
	double y = ((double)tmpRight / (double)tmpLeft);
	res.m_x = x;
	res.m_y = y;
	return res;
}
//=======================================================
//Function:判断矩形是否和线段交叉
//Author:陈绩
//CreateTime:2023-02-07
//=======================================================
bool LayoutConstraint_Rectangle::LineCrossRectangleJudge(RectangleBox I_Rectangle, Point2D i_start, Point2D i_end)
{
	vector<Point2D> RectangleBoxPoints = I_Rectangle.GetRectangleBoxPoints();
	Point2D Point1, Point2, Point3, Point4;
	Point1 = RectangleBoxPoints[0];
	Point2 = RectangleBoxPoints[1];
	Point3 = RectangleBoxPoints[2];
	Point4 = RectangleBoxPoints[3];
	if (LineCrossJudge(Point1, Point2, i_start, i_end) || LineCrossJudge(Point2, Point3, i_start, i_end) ||
		LineCrossJudge(Point3, Point4, i_start, i_end) || LineCrossJudge(Point4, Point1, i_start, i_end))
	{
		return true;
	}
	return false;
}
//=======================================================
//Function:判断线段是否在矩形内
//Author:陈绩
//CreateTime:2023-02-07
//=======================================================
bool LayoutConstraint_Rectangle::LineInRectangleJudge(RectangleBox I_Rectangle, Point2D i_start, Point2D i_end)
{
	if (Point2DInRectangleJudge(I_Rectangle, i_start) && Point2DInRectangleJudge(I_Rectangle, i_end))
	{
		return true;
	}
	return false;
}

//=======================================================
//Function:得到矩形是否相交
//Author:陈绩
//CreateTime:2023-02-06
//=======================================================
bool LayoutConstraint_Rectangle::RectanglesCrossJudge(RectangleBox I_Rectangle, RectangleBox J_Rectangle)
{
	vector<Point2D> RectangleBoxPoints = I_Rectangle.GetRectangleBoxPoints();
	Point2D Point1, Point2, Point3, Point4;
	Point1 = RectangleBoxPoints[0];
	Point2 = RectangleBoxPoints[1];
	Point3 = RectangleBoxPoints[2];
	Point4 = RectangleBoxPoints[3];
	if (LineCrossRectangleJudge(J_Rectangle, Point1, Point2))
	{
		return true;
	}
	if (LineCrossRectangleJudge(J_Rectangle, Point2, Point3))
	{
		return true;
	}
	if (LineCrossRectangleJudge(J_Rectangle, Point3, Point4))
	{
		return true;
	}
	if (LineCrossRectangleJudge(J_Rectangle, Point4, Point1))
	{
		return true;
	}
	return false;

}
//=======================================================
//Function:判断三条边是否可以构成三角形
//Author:陈绩
//CreateTime:2023-02-11
//=======================================================
bool LayoutConstraint_Rectangle::JudgeTriangle(double a, double b, double c)
{
	if (((a + b) > c) && ((b + c) > a) && ((a + c) > b))
	{
		return true;
	}
	return false;
}
//=======================================================
//Function:得到一个点以另一个点旋转一定角度之后的坐标
//Author:陈绩
//CreateTime:2023-02-11
//=======================================================
Point2D  LayoutConstraint_Rectangle::RevolvePoint(Point2D BasePoint, Point2D OriginPoint, double angle)
{
	Point2D res;
	double x = (OriginPoint.m_x - BasePoint.m_x)*cos(angle) - (OriginPoint.m_y - BasePoint.m_y)*sin(angle) + BasePoint.m_x;
	double y = (OriginPoint.m_x - BasePoint.m_x)*sin(angle) + (OriginPoint.m_y - BasePoint.m_y)*cos(angle) + BasePoint.m_y;
	res.m_x = x;
	res.m_y = y;
	return res;
}
//=======================================================
//Function:依据三角形的三个点的坐标得到三角形的角度(a2= b2+c2-2bcCosA)
//Author:陈绩
//CreateTime:2023-02-11
//=======================================================
bool  LayoutConstraint_Rectangle::CalculateAngleByPointsInTriangle(Point2D point1, Point2D point2, Point2D point3, double &angle1, double &angle2, double &angle3)
{
	double a = sqrt(pow(point2.m_x - point3.m_x, 2) + pow(point2.m_y - point3.m_y, 2));
	double b = sqrt(pow(point3.m_x - point1.m_x, 2) + pow(point3.m_y - point1.m_y, 2));
	double c = sqrt(pow(point1.m_x - point2.m_x, 2) + pow(point1.m_y - point2.m_y, 2));
	if (!JudgeTriangle(a, b, c))
	{
		return false;
	}
	angle1 = acos((pow(b, 2) + pow(c, 2) - pow(a, 2)) / (2 * b * c));
	angle2 = acos((pow(a, 2) + pow(c, 2) - pow(b, 2)) / (2 * a * c));
	angle3 = acos((pow(a, 2) + pow(b, 2) - pow(c, 2)) / (2 * a * b));
	return true;
}
//=======================================================
//Function:得到矩形与线束交点的数量
//Author:陈绩
//CreateTime:2023-02-05
//=======================================================
int  LayoutConstraint_Rectangle::LineCrossRectangleNum(RectangleBox I_Rectangle, Point2D i_start, Point2D i_end)
{
	vector<Point2D> RectangleBoxPoints = I_Rectangle.GetRectangleBoxPoints();
	Point2D Point1, Point2, Point3, Point4;
	Point1 = RectangleBoxPoints[0];
	Point2 = RectangleBoxPoints[1];
	Point3 = RectangleBoxPoints[2];
	Point4 = RectangleBoxPoints[3];
	int count = 0;
	if (LineCrossJudge(Point1, Point2, i_start, i_end))
	{
		count++;
	}
	if (LineCrossJudge(Point2, Point3, i_start, i_end))
	{
		count++;
	}
	if (LineCrossJudge(Point3, Point4, i_start, i_end))
	{
		count++;
	}
	if (LineCrossJudge(Point4, Point4, i_start, i_end))
	{
		count++;
	}
	return count;
}

//=======================================================
//Function:判断两个向量之间夹角是顺时针还是逆时针
//Author:陈绩
//CreateTime:2023-02-05
//=======================================================
bool LayoutConstraint_Rectangle::JudgeMoveDirectionVector2D(Vector2D& newVector2D, Vector2D& oldVector2D)
{
	if ((oldVector2D.X() * newVector2D.Y() - oldVector2D.Y() * newVector2D.X()) >= 0.0)
	{
		return true;
	}
	else
	{
		return false;
	}
}

//=======================================================
//Function:从圆和一条直线相交得到两个交点
//Author:陈绩
//CreateTime:2023-02-05
//=======================================================
pair<Point2D, Point2D> LayoutConstraint_Rectangle::CalculateCrossPoint(Point2D startP, Point2D endP, Point2D agvP, double len)
{
	pair<Point2D, Point2D> res;
	Vector2D base(endP.m_x - startP.m_x, endP.m_y - startP.m_y);
	double r = ((agvP.m_x - startP.m_x) * base.X() + (agvP.m_y - startP.m_y) * base.Y()) / (base.X() * base.X() + base.Y() * base.Y());
	Point2D Pr;//圆心到直线的垂线交点
	Pr.m_x = startP.m_x + r * base.X();
	Pr.m_y = startP.m_y + r * base.Y();
	//线段单位向量
	Vector2D e((endP.m_x - startP.m_x) / base.length(), (endP.m_y - startP.m_y) / base.length());
	//
	double base2 = sqrt(len * len - (pow((Pr.m_x - agvP.m_x), 2) + pow((Pr.m_y - agvP.m_y), 2)));
	Point2D A, B;
	A.m_x = Pr.m_x + base2 * e.X();
	A.m_y = Pr.m_y + base2 * e.Y();
	B.m_x = Pr.m_x - base2 * e.X();
	B.m_y = Pr.m_y - base2 * e.Y();
	res.first = A;
	res.second = B;
	return res;
}
//=======================================================
//Function:判断一个矩阵是否在另一个矩形内部,判断J_RectangleBox是否在I_Rectangle内部
//Author:陈绩
//CreateTime:2023-02-08
//=======================================================
bool LayoutConstraint_Rectangle::RectangleInRectangle(RectangleBox I_Rectangle, RectangleBox J_Rectangle)
{
	vector<Point2D> RectangleBoxPoints1 = I_Rectangle.GetRectangleBoxPoints();
	vector<Point2D> RectangleBoxPoints2 = J_Rectangle.GetRectangleBoxPoints();
	Point2D Point1, Point2, Point3, Point4;//I_Rectangle的四个点
	Point2D Point5, Point6, Point7, Point8;//J_Rectangle的四个点
	Point1 = RectangleBoxPoints1[0];
	Point2 = RectangleBoxPoints1[1];
	Point3 = RectangleBoxPoints1[2];
	Point4 = RectangleBoxPoints1[3];
	Point5 = RectangleBoxPoints2[0];
	Point6 = RectangleBoxPoints2[1];
	Point7 = RectangleBoxPoints2[2];
	Point8 = RectangleBoxPoints2[3];
	if (Point2DInRectangleJudge(I_Rectangle, Point5) && Point2DInRectangleJudge(I_Rectangle, Point6) && Point2DInRectangleJudge(I_Rectangle, Point7) &&
		Point2DInRectangleJudge(I_Rectangle, Point8))
	{
		return true;
	}
	return false;
}
//=======================================================
//Function:得到两个线段的叉积p1 p2| X |p1 p|
//Author:陈绩
//CreateTime:2023-02-07
//=======================================================
double LayoutConstraint_Rectangle::GetCross(Point2D p, Point2D p1, Point2D p2)
{
	return  (p2.m_x - p1.m_x)*(p.m_y - p1.m_y) - (p2.m_y - p1.m_y)*(p.m_x - p1.m_x);
}
//=======================================================
//Function:判断点是否在矩形内部
//Author:陈绩
//CreateTime:2023-02-07
//=======================================================
bool LayoutConstraint_Rectangle::Point2DInRectangleJudge(RectangleBox I_Rectangle, Point2D p)
{
	vector<Point2D> RectangleBoxPoints = I_Rectangle.GetRectangleBoxPoints();
	Point2D Point1, Point2, Point3, Point4;
	Point1 = RectangleBoxPoints[0];
	Point2 = RectangleBoxPoints[1];
	Point3 = RectangleBoxPoints[2];
	Point4 = RectangleBoxPoints[3];
	return ((GetCross(Point1, p, Point2)*GetCross(Point3, p, Point4)) >= 0 && (GetCross(Point1, p, Point4)*GetCross(Point3, p, Point2)) >= 0);
}
//=======================================================
//Function:计算单独查看两根交叉线束(AB与CD)得到四个可以剥离线束的线束新的终点
//Author:陈绩
//CreateTime:2023-02-05
//=======================================================
vector<Point2D> LayoutConstraint_Rectangle::CalcuatePrestorePoints(Point2D I_startP, Point2D I_endP, Point2D J_startP, Point2D J_endP)
{
	Point2D newEnd1, newEnd2, newEnd3, newEnd4;//四种旋转之后当前线束end点位置坐标
	vector<Point2D> newEndList;
	pair<Point2D, Point2D>pair1, pair2, pair3;//需要使用三次圆和直线交叉函数得到三个结果
	Vector2D AC, AD, AE, AF;//AB和CD是需要分离的线束，EF分别是AC与AD和圆的交点
	//从CD,AC,AD做出三条直线
	pair1 = CalculateCrossPoint(J_startP, J_endP, I_startP, sqrt(pow((I_startP.m_x - I_endP.m_x), 2) + pow((I_startP.m_y - I_endP.m_y), 2)));
	pair2 = CalculateCrossPoint(I_startP, J_startP, I_startP, sqrt(pow((I_startP.m_x - I_endP.m_x), 2) + pow((I_startP.m_y - I_endP.m_y), 2)));
	pair3 = CalculateCrossPoint(I_startP, J_endP, I_startP, sqrt(pow((I_startP.m_x - I_endP.m_x), 2) + pow((I_startP.m_y - I_endP.m_y), 2)));

	newEnd1 = pair1.first;
	newEnd2 = pair1.second;

	AC.SetXY(I_startP.m_x - J_startP.m_x, I_startP.m_y - J_startP.m_y);
	AD.SetXY(I_startP.m_x - J_endP.m_x, I_startP.m_y - J_endP.m_y);
	AE.SetXY(I_startP.m_x - pair2.first.m_x, I_startP.m_y - pair2.first.m_y);//并非最终的E(有两个可能first或second)
	AF.SetXY(I_startP.m_x - pair3.first.m_x, I_startP.m_y - pair3.first.m_y);//并非最终的E(有两个可能first或second)
	if (fabs(AC.X() * AE.Y() - AC.Y() * AE.X()) < 1.0e-5)
	{
		newEnd3 = pair2.first;
	}
	else
	{
		newEnd3 = pair2.second;
	}
	if (fabs(AD.X() * AF.Y() - AD.Y() * AF.X()) < 1.0e-5)
	{
		newEnd4 = pair3.first;
	}
	else
	{
		newEnd4 = pair3.second;
	}
	newEndList.push_back(newEnd1);
	newEndList.push_back(newEnd2);
	newEndList.push_back(newEnd3);
	newEndList.push_back(newEnd4);
	return newEndList;
}

//=======================================================
//Function:计算不同线束中的两个矩形旋转多少度才能刚好分离
//Author:陈绩
//CreateTime:2023-02-15
//=======================================================
double LayoutConstraint_Rectangle::CalculateAngleForRectanglesCross(const WireHarnessSegmentPointer& I_Segment, int i, const WireHarnessSegmentPointer& J_Segment, int j, double everyTimestepAngle)
{
	double resAngle = 0;//计数角度叠加最后输出
	RectangleBox I_Rectangle = *(I_Segment->GetRectangleBox(i));
	RectangleBox J_Rectangle = *(J_Segment->GetRectangleBox(j));
	Point2D i_startP, j_startP;
	double point[2];//临时存储坐标的变量
	I_Segment->GetStartPoint(point);
	i_startP.m_x = point[0];
	i_startP.m_y = point[1];
	J_Segment->GetStartPoint(point);
	j_startP.m_x = point[0];
	j_startP.m_y = point[1];
	(I_Rectangle).RevolveByPoint(i_startP, 0.0);
	(J_Rectangle).RevolveByPoint(j_startP, 0.0);
	while ((RectanglesCrossJudge(I_Rectangle, J_Rectangle) || RectangleInRectangle(I_Rectangle, J_Rectangle) || RectangleInRectangle(J_Rectangle, I_Rectangle))&&(fabs(resAngle) < 0.1))
	{
		resAngle += everyTimestepAngle;
		I_Rectangle.RevolveByPoint(i_startP, everyTimestepAngle / PI * 180);
	}
	return resAngle;
}
//=======================================================
//Function:计算不同线束中一个矩形和另一个线束相交，这个含有矩形的线束旋转多少度才能刚好分离,函数形参左边的是需要旋转的线束
//Author:陈绩
//CreateTime:2023-02-15
//=======================================================
double LayoutConstraint_Rectangle::CalculateAngleForRectangleCrossLine(const WireHarnessSegmentPointer& I_Segment, int i, const WireHarnessSegmentPointer& J_Segment,double everyTimestepAngle)
{
	double resAngle = 0;//计数角度叠加最后输出
	RectangleBox I_Rectangle = *(I_Segment->GetRectangleBox(i));
	Point2D i_startP, j_startP, j_endP;
	double point[2];//临时存储坐标的变量
	I_Segment->GetStartPoint(point);
	i_startP.m_x = point[0];
	i_startP.m_y = point[1];
	J_Segment->GetStartPoint(point);
	j_startP.m_x = point[0];
	j_startP.m_y = point[1];
	J_Segment->GetEndPoint(point);
	j_endP.m_x = point[0];
	j_endP.m_y = point[1];
	(I_Rectangle).RevolveByPoint(i_startP, 0);
	while ((LineCrossRectangleJudge(I_Rectangle, j_startP, j_endP)) && (fabs(resAngle) < 0.1))
	{
		resAngle += everyTimestepAngle;
		I_Rectangle.RevolveByPoint(i_startP, everyTimestepAngle / PI * 180);
	}
	return resAngle;
}
//=======================================================
//Function:计算一个线束旋转多少角度才能最优分离当前矩阵
//Author:陈绩
//CreateTime:2023-02-16
//=======================================================
double LayoutConstraint_Rectangle::CalculateAngleForLineCrossRectangle(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointer& J_Segment, int j, double everyTimestepAngle)
{
	double resAngle = 0;//计数角度叠加最后输出
	RectangleBox J_Rectangle = *(J_Segment->GetRectangleBox(j));
	Point2D i_startP, i_endP;
	double point[2];//临时存储坐标的变量
	I_Segment->GetStartPoint(point);
	i_startP.m_x = point[0];
	i_startP.m_y = point[1];
	I_Segment->GetEndPoint(point);
	i_endP.m_x = point[0];
	i_endP.m_y = point[1];
	while ((LineCrossRectangleJudge(J_Rectangle, i_startP, i_endP))&&(fabs(resAngle)<0.1))
	{
		resAngle += everyTimestepAngle;
		i_endP = RevolvePoint(i_startP, i_endP, everyTimestepAngle / PI * 180);
	}
	return resAngle;
}



//================================================================================================================================
//Function:将i线束与每个矩形交叉时需要调整的角度存入数组，包括i线束的矩形让它旋转的角度也存入数组，选择最终旋转方向依旧是
//服从大多数的原则，对比两个方向上那一边旋转解除的交叉最多，选择那个方向旋转最大的那个向量
//Author:陈绩
//CreateTime:2023-2-17
//================================================================================================================================
double LayoutConstraint_Rectangle::CalculateBetterAngle(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointerList& SegmentList)
{
	double res = 0;
	if (I_Segment == NULL)
	{
		return res;
	}
	//找到服从大多数的旋转方向
	if (m_fAngleBiasList_side1.size() == 0 && m_fAngleBiasList_side2.size() == 0)
	{
		return res;
	}
	else if (m_fAngleBiasList_side1.size()>0 && m_fAngleBiasList_side1.size() >= m_fAngleBiasList_side2.size())
	{
		sort(m_fAngleBiasList_side1.begin(), m_fAngleBiasList_side1.end());
		res = *(m_fAngleBiasList_side1.begin());
		return res;
	}
	else
	{
		sort(m_fAngleBiasList_side2.begin(), m_fAngleBiasList_side2.end());
		res = *(m_fAngleBiasList_side2.begin());
		return res;
	}
}


//=======================================================
//Function:得到当前线束两个方向上的所有旋转向量，放入向量数组
//Author:陈绩
//CreateTime:2023-2-18
//=======================================================
bool LayoutConstraint_Rectangle::CalculateAngleBiasList(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointerList& SegmentList)
{
	WireHarnessSegmentPointer J_Segment;
	for (int j = 0; j < SegmentList.size(); j++)
	{
		J_Segment = SegmentList[j];
		if (I_Segment == J_Segment)
		{
			continue;
		}
		bool rectangleCross = LinesRelationJudge(I_Segment, J_Segment);//判断两个线束在矩阵约束中是否有需要调整的需求
		if (rectangleCross)
		{
			m_ICrossNumber++;
			CalculateAngleForLines(I_Segment, J_Segment);//计算两个线束中I_Segment关于J_Segment需要调整的角度
		}
	}
	return false;
}
//=======================================================
//Function:判断当前标注框有与相交问题与否,是则返回true,否则返回false
//Author:陈绩
//CreateTime:2023-6-21
//=======================================================
bool   LayoutConstraint_Rectangle::JudgeRectangleAllCross(WireHarnessSegmentPointerList& SegmentList, const WireHarnessSegmentPointer& I_Segment, RectangleBox *I_Rectangle)
{
	for (int i = 0; i < SegmentList.size(); i++)
	{
		WireHarnessSegmentPointer CurSegment = SegmentList[i];
		Point2D startP, endP;
		double point[2];//临时存储坐标的变量
		CurSegment->GetStartPoint(point);
		startP.m_x = point[0];
		startP.m_y = point[1];
		CurSegment->GetEndPoint(point);
		endP.m_x = point[0];
		endP.m_y = point[1];
		bool flagLineCross = LineCrossRectangleJudge(*I_Rectangle, startP, endP);
		if (flagLineCross == true)
		{
			return true;
		}
	}
	for (int i = 0; i < SegmentList.size(); i++)
	{
		WireHarnessSegmentPointer CurSegment = SegmentList[i];
		for (int j = 0; j < CurSegment->GetRectangleNum(); j++)
		{
			RectangleBox  *CurRectangle = CurSegment->GetRectangleBox(j);
			if (CurRectangle != I_Rectangle)
			{
				if (RectanglesCrossJudge(*CurRectangle, *I_Rectangle) ||
					RectangleInRectangle(*CurRectangle, *I_Rectangle) ||
					RectangleInRectangle(*I_Rectangle, *CurRectangle))
				{
					return true;
				}
			}
		}
	}
	return false;
}
//=======================================================
//Function:判断两个线束在矩阵约束中是否有需要调整的需求
//Author:陈绩
//CreateTime:2023-2-18
//=======================================================
bool   LayoutConstraint_Rectangle::LinesRelationJudge(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointer& J_Segment)
{
	int I_RectangleNum, J_RectangleNum;
	I_RectangleNum = I_Segment->GetRectangleNum();
	J_RectangleNum = J_Segment->GetRectangleNum();
	RectangleBox J_Rectangle, I_Rectangle;
	Point2D i_startP, i_endP, j_startP, j_endP;
	double point[2];//临时存储坐标的变量
	I_Segment->GetStartPoint(point);
	i_startP.m_x = point[0];
	i_startP.m_y = point[1];
	I_Segment->GetEndPoint(point);
	i_endP.m_x = point[0];
	i_endP.m_y = point[1];
	J_Segment->GetStartPoint(point);
	j_startP.m_x = point[0];
	j_startP.m_y = point[1];
	J_Segment->GetEndPoint(point);
	j_endP.m_x = point[0];
	j_endP.m_y = point[1];
	for (int i = 0; i < J_RectangleNum; i++)
	{
		J_Rectangle = *(J_Segment->GetRectangleBox(i));
		if (LineCrossRectangleJudge(J_Rectangle, i_startP, i_endP))
		{
			cout << "LineRectanglecross" << endl;
			return true;
		}
	}
	for (int i = 0; i < I_RectangleNum; i++)
	{
		I_Rectangle = *(I_Segment->GetRectangleBox(i));
		if (LineCrossRectangleJudge(I_Rectangle, j_startP, j_endP))
		{
			cout << "LineRectanglecross" << endl;
			return true;
		}
	}
	for (int i = 0; i < I_RectangleNum; i++)
	{
		for (int j = 0; j < J_RectangleNum; j++)
		{
			if (RectanglesCrossJudge(*(I_Segment->GetRectangleBox(i)), *(J_Segment->GetRectangleBox(j))) ||
				RectangleInRectangle(*(I_Segment->GetRectangleBox(i)), *(J_Segment->GetRectangleBox(j))) ||
				RectangleInRectangle(*(J_Segment->GetRectangleBox(j)), *(I_Segment->GetRectangleBox(i))))
			{
				cout << "Rectanglecross" << endl;
				return true;
			}
		}
	}
	return false;
}
//=======================================================
//Function:判断两个线束计算两个线束中I_Segment关于J_Segment需要调整的角度
//Author:陈绩
//CreateTime:2023-2-18
//=======================================================
bool LayoutConstraint_Rectangle::CalculateAngleForLines(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointer& J_Segment)
{
	int I_RectangleNum, J_RectangleNum;
	I_RectangleNum = I_Segment->GetRectangleNum();
	J_RectangleNum = J_Segment->GetRectangleNum();
	RectangleBox J_Rectangle, I_Rectangle;
	Point2D i_startP, i_endP, j_startP, j_endP;
	double angle1 = 0;   //临时保存角度
	double angle2 = 0;   //临时保存角度
	double point[2];//临时存储坐标的变量
	I_Segment->GetStartPoint(point);
	i_startP.m_x = point[0];
	i_startP.m_y = point[1];
	I_Segment->GetEndPoint(point);
	i_endP.m_x = point[0];
	i_endP.m_y = point[1];
	J_Segment->GetStartPoint(point);
	j_startP.m_x = point[0];
	j_startP.m_y = point[1];
	J_Segment->GetEndPoint(point);
	j_endP.m_x = point[0];
	j_endP.m_y = point[1];
	for (int i = 0; i < J_RectangleNum; i++)
	{
		J_Rectangle = *(J_Segment->GetRectangleBox(i));
		if (LineCrossRectangleJudge(J_Rectangle, i_startP, i_endP))
		{
			angle1= CalculateAngleForLineCrossRectangle(I_Segment, J_Segment, i,0.001);
			angle2= CalculateAngleForLineCrossRectangle(I_Segment, J_Segment, i,-0.001);
			if (fabs(angle1) <= fabs(angle2))
			{
				m_fAngleBiasList_side1.push_back(angle1);
		    }
			else 
			{
				m_fAngleBiasList_side2.push_back(angle2);
			}
		}
	}
	for (int i = 0; i < I_RectangleNum; i++)
	{
		I_Rectangle = *(I_Segment->GetRectangleBox(i));
		if (LineCrossRectangleJudge(I_Rectangle, j_startP, j_endP))
		{
			angle1 = CalculateAngleForRectangleCrossLine(I_Segment, i, J_Segment,0.001);
			angle2 = CalculateAngleForRectangleCrossLine(I_Segment, i, J_Segment,-0.001);
			if (fabs(angle1) <= fabs(angle2))
			{
				m_fAngleBiasList_side1.push_back(angle1);
			}
			else
			{
				m_fAngleBiasList_side2.push_back(angle2);
			}

		}



	}
	for (int i = 0; i < I_RectangleNum; i++)
	{
		for (int j = 0; j < J_RectangleNum; j++)
		{
			I_Rectangle = *(I_Segment->GetRectangleBox(i));
			J_Rectangle = *(J_Segment->GetRectangleBox(j));
			if (RectanglesCrossJudge(I_Rectangle, J_Rectangle) || RectangleInRectangle(I_Rectangle, J_Rectangle) || RectangleInRectangle(J_Rectangle, I_Rectangle))
			{
				angle1 = CalculateAngleForRectanglesCross(I_Segment, i, J_Segment, j,0.001);
				angle2 = CalculateAngleForRectanglesCross(I_Segment, i, J_Segment, j,-0.001);
				if (fabs(angle1) <= fabs(angle2))
				{
					m_fAngleBiasList_side1.push_back(angle1);
				}
				else
				{
					m_fAngleBiasList_side2.push_back(angle2);
				}
			}
		}
	}
	return true;
}
//=======================================================
//Function:判断两个线束计算两个线束中I_Segment关于J_Segment需要调整的角度
//Author:陈绩
//CreateTime:2023-2-18
//=======================================================
Vector2D LayoutConstraint_Rectangle::TranslateAngleToVector2D(const WireHarnessSegmentPointer& I_Segment, double resAngle)
{
	Vector2D res;
	Point2D i_startP, i_endP, i_newendP;
	double point[2];//临时存储坐标的变量
	I_Segment->GetStartPoint(point);
	i_startP.m_x = point[0];
	i_startP.m_y = point[1];
	I_Segment->GetEndPoint(point);
	i_endP.m_x = point[0];
	i_endP.m_y = point[1];
	i_newendP = RevolvePoint(i_startP, i_endP, resAngle / PI * 180);
	res.SetXY(i_newendP.m_x - i_endP.m_x, i_newendP.m_y - i_endP.m_y);
	return  res;
}

