#include "LayoutConstraint_Crossing.h"

LayoutConstraint_Crossing::LayoutConstraint_Crossing()
{
	m_IBreakThroughTime = 50;
	m_ICrossNumber = 0;
	m_fVector2DBias.SetXY(0.0, 0.0);
	m_fVector2DBiasList_side1.clear();
	m_fVector2DBiasList_side2.clear();
	SetWeight(1.1);
}

bool LayoutConstraint_Crossing::InitConfiguration(Json::Value root)
{
	m_ICrossNumber =50;
	m_fVector2DBias.SetXY(0.0, 0.0);
	m_fVector2DBiasList_side1.clear();
	m_fVector2DBiasList_side2.clear();
	SetWeight(1.1);
	return true;
}

//=======================================================
//Function:计算调整矢量
//Author:陈绩
//CreateTime:2022-12-19
//=======================================================
bool LayoutConstraint_Crossing::CalculateMoveVector2D(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList)
{
	SetConfigurationForSpecialSegment(nIndex, nJndex, SegmentList);
	if (nIndex < 0 || nIndex >= SegmentList.size())
	{
		return false;
	}
	Json::Value root;
	Vector2D moveVector2D;
	WireHarnessSegmentPointer pCurSegment1 = SegmentList[nIndex];
	WireHarnessSegmentPointer pCurSegment2 = SegmentList[nJndex];
	JudegBreakThroughTime(nIndex);
	moveVector2D = CalculateVector2D(pCurSegment1, pCurSegment2, nIndex,nJndex);
	m_MoveVector2D.SetXY(moveVector2D.X(), moveVector2D.Y());
	//InitConfiguration(root);
	return true;
	
}
//=======================================================
//Function:设置当前线束对于交叉约束参数的设置
//Author:陈绩
//CreateTime:2023-4-19
//=======================================================
bool LayoutConstraint_Crossing::SetConfiguration(const WireHarnessSegmentPointer& Segment)
{
	SetWeight(Segment->GetAngleWeight());
	return true;
}
//=======================================================
//Function:临界点转向判定转向函数
//Author:陈绩
//CreateTime:2023-3-2
//=======================================================
bool LayoutConstraint_Crossing::JudegBreakThroughTime(int nIndex)
{
	if (m_Vector2DBiasList_sideCount.find(nIndex) != m_Vector2DBiasList_sideCount.end())
	{
		auto iter = m_Vector2DBiasList_sideCount.find(nIndex);

		pair<bool, int> Curpair = iter->second;
		pair<bool, int> respair;
		if (Curpair.second >= m_IBreakThroughTime)
		{
			respair.first = !Curpair.first;
			respair.second = 0;
			m_Vector2DBiasList_sideCount[nIndex] = respair;
		}
		return true;
	}
	else
	{
		return false;
	}

}
//=======================================================
//Function:判断两线段是否相交
//Author:陈绩
//CreateTime:2022-12-19
//=======================================================
bool LayoutConstraint_Crossing::LineCrossJudge(const WireHarnessSegmentPointer& I_Segment1, const WireHarnessSegmentPointer& J_Segment2)
{

	double i_start[2], i_end[2];
	double j_start[2], j_end[2];
	I_Segment1->GetStartPoint(i_start);
	I_Segment1->GetEndPoint(i_end);
	J_Segment2->GetStartPoint(j_start);
	J_Segment2->GetEndPoint(j_end);
	if (max(i_start[0], i_end[0]) < min(j_start[0], j_end[0]) || max(j_start[0], j_end[0]) < min(i_start[0], i_end[0]) ||
		max(i_start[1], i_end[1]) < min(j_start[1], j_end[1]) || max(j_start[1], j_end[1]) < min(i_start[1], i_end[1]))
	{
		return false;
	}
	if ((((i_start[0] - j_start[0]) * (j_end[1] - j_start[1]) - (i_start[1] - j_start[1]) * (j_end[0] - j_start[0])) *
		((i_end[0] - j_start[0]) * (j_end[1] - j_start[1]) - (i_end[1] - j_start[1]) * (j_end[0] - j_start[0]))) > 0 ||
		(((j_start[0] - i_start[0]) * (i_end[1] - i_start[1]) - (j_start[1] - i_start[1]) * (i_end[0] - i_start[0])) *
		((j_end[0] - i_start[0]) * (i_end[1] - i_start[1]) - (j_end[1] - i_start[1]) * (i_end[0] - i_start[0]))) > 0)
	{
		return false;
	}
	if ((I_Segment1->GetParent() == J_Segment2->GetParent())
		|| (I_Segment1->GetParent() == J_Segment2)
		|| (J_Segment2->GetParent() == I_Segment1))
	{
		return  false;
	}
	return true;
}

//=======================================================
//Function:得到Point2D两个线束的交点
//Author:陈绩
//CreateTime:2022-12-19
//=======================================================
Point2D LayoutConstraint_Crossing::LineCrossPoint(const WireHarnessSegmentPointer& I_Segment1, const WireHarnessSegmentPointer& J_Segment2)
{
	Point2D res(0.0, 0.0);
	double i_start[2], i_end[2];
	double j_start[2], j_end[2];
	I_Segment1->GetStartPoint(i_start);
	I_Segment1->GetEndPoint(i_end);
	J_Segment2->GetStartPoint(j_start);
	J_Segment2->GetEndPoint(j_end);
	Point2D A, B, C, D;
	A.m_x = i_start[0]; A.m_y = i_start[1];
	B.m_x = i_end[0];   B.m_y = i_end[1];
	C.m_x = j_start[0]; C.m_y = j_start[1];
	D.m_x = j_end[0];   D.m_y = j_end[1];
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
//Function:计算单独查看两根交叉线束(AB与CD)需要调整的矢量
//Author:陈绩
//CreateTime:2022-12-19
//=======================================================
Vector2D LayoutConstraint_Crossing::CalcuateAngleBias(const WireHarnessSegmentPointer& I_Segment1, const WireHarnessSegmentPointer& J_Segment2, Point2D& newEnd)
{
	Point2D newEnd1, newEnd2, newEnd3, newEnd4;//四种旋转之后当前线束end点位置坐标
	Point2D I_startP, I_endP, J_startP, J_endP;//初始两条线束的位置坐标
	pair<Point2D, Point2D>pair1, pair2, pair3;//需要使用三次圆和直线交叉函数得到三个结果
	Vector2D AC, AD, AE, AF;//AB和CD是需要分离的线束，EF分别是AC与AD和圆的交点
	double fpoint2D[2];//临时存储单个点的信息,用于初始化
	I_Segment1->GetStartPoint(fpoint2D);
	I_startP.m_x = fpoint2D[0];
	I_startP.m_y = fpoint2D[1];
	I_Segment1->GetEndPoint(fpoint2D);
	I_endP.m_x = fpoint2D[0];
	I_endP.m_y = fpoint2D[1];
	J_Segment2->GetStartPoint(fpoint2D);
	J_startP.m_x = fpoint2D[0];
	J_startP.m_y = fpoint2D[1];
	J_Segment2->GetEndPoint(fpoint2D);
	J_endP.m_x = fpoint2D[0];
	J_endP.m_y = fpoint2D[1];
	//从CD,AC,AD做出三条直线
	pair1 = CalculateCrossPoint(J_startP, J_endP, I_startP, I_Segment1->GetLength());
	pair2 = CalculateCrossPoint(I_startP, J_startP, I_startP, I_Segment1->GetLength());
	pair3 = CalculateCrossPoint(I_startP, J_endP, I_startP, I_Segment1->GetLength());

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
	//这四个newEnd点均可以使得AB与CD解除交叉关系，我们选择向量和绝对值最小的
	//计算需要的四个向量中向量的length最小值选择这个向量
	Vector2D moveVector2D_1, moveVector2D_2, moveVector2D_3, moveVector2D_4;
	moveVector2D_1.SetXY(newEnd1.m_x - I_endP.m_x, newEnd1.m_y - I_endP.m_y);
	moveVector2D_2.SetXY(newEnd2.m_x - I_endP.m_x, newEnd2.m_y - I_endP.m_y);
	moveVector2D_3.SetXY(newEnd3.m_x - I_endP.m_x, newEnd3.m_y - I_endP.m_y);
	moveVector2D_4.SetXY(newEnd4.m_x - I_endP.m_x, newEnd4.m_y - I_endP.m_y);
	if (moveVector2D_1 < moveVector2D_2 && moveVector2D_1 < moveVector2D_3
		&& moveVector2D_1 < moveVector2D_4)
	{
		newEnd = newEnd1;
		return moveVector2D_1;
	}
	else if (moveVector2D_2 < moveVector2D_3 && moveVector2D_2 < moveVector2D_4)
	{
		newEnd = newEnd2;
		return moveVector2D_2;
	}
	else if (moveVector2D_3 < moveVector2D_4)
	{
		newEnd = newEnd3;
		return moveVector2D_3;
	}
	else
	{
		newEnd = newEnd4;
		return moveVector2D_4;
	}
}
//=======================================================
//Function:在第一次方向确定之后得到当前方向的向量
//Author:陈绩
//CreateTime:2023-3-2
//=======================================================
Vector2D LayoutConstraint_Crossing::CalcuateAngleBiasForOneDirection(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointer& J_Segment, bool direction, Point2D &newEndP)
{
	vector<Point2D> fourEndPList = CalcuateAngleBiasEndPoints(I_Segment, J_Segment);
	vector<Point2D> twoPosibleEndP;
	Vector2D resVector2D, A, B;
	Point2D oldStartP, oldEndP;
	double fpoint2D[2];//临时存储单个点的信息,用于初始化
	I_Segment->GetStartPoint(fpoint2D);
	oldStartP.m_x = fpoint2D[0];
	oldStartP.m_y = fpoint2D[1];
	I_Segment->GetEndPoint(fpoint2D);
	oldEndP.m_x = fpoint2D[0];
	oldEndP.m_y = fpoint2D[1];
	for (int i = 0; i < fourEndPList.size(); i++)
	{
		if ((GetCross(fourEndPList[i], oldStartP, oldEndP) >= 1.0e-5) && (direction == true))
		{
			twoPosibleEndP.push_back(fourEndPList[i]);
		}
		if ((GetCross(fourEndPList[i], oldStartP, oldEndP) < 0) && (direction == false))
		{
			twoPosibleEndP.push_back(fourEndPList[i]);
		}
	}
	if (twoPosibleEndP.size() == 1)
	{
		resVector2D.SetXY(twoPosibleEndP[0].m_x - oldEndP.m_x, twoPosibleEndP[0].m_y - oldEndP.m_y);
		return resVector2D;
	}
	else if (twoPosibleEndP.size() == 2)
	{
		A.SetXY(twoPosibleEndP[0].m_x - oldEndP.m_x, twoPosibleEndP[0].m_y - oldEndP.m_y);
		B.SetXY(twoPosibleEndP[1].m_x - oldEndP.m_x, twoPosibleEndP[1].m_y - oldEndP.m_y);
		return A.length() <= B.length() ? A : B;
	}
	else
	{
		resVector2D.SetXY(0, 0);
		return resVector2D;
	}

}
//=======================================================
//Function:计算单独查看两根交叉线束(AB与CD),AB最后调整的可能的四个终点坐标
//Author:陈绩
//CreateTime:2023-3-2
//=======================================================
vector<Point2D> LayoutConstraint_Crossing::CalcuateAngleBiasEndPoints(const WireHarnessSegmentPointer& I_Segment1, const WireHarnessSegmentPointer& J_Segment2)
{
	vector<Point2D> res;
	Point2D newEnd1, newEnd2, newEnd3, newEnd4;//四种旋转之后当前线束end点位置坐标
	Point2D I_startP, I_endP, J_startP, J_endP;//初始两条线束的位置坐标
	pair<Point2D, Point2D>pair1, pair2, pair3;//需要使用三次圆和直线交叉函数得到三个结果
	Vector2D AC, AD, AE, AF;//AB和CD是需要分离的线束，EF分别是AC与AD和圆的交点
	double fpoint2D[2];//临时存储单个点的信息,用于初始化
	I_Segment1->GetStartPoint(fpoint2D);
	I_startP.m_x = fpoint2D[0];
	I_startP.m_y = fpoint2D[1];
	I_Segment1->GetEndPoint(fpoint2D);
	I_endP.m_x = fpoint2D[0];
	I_endP.m_y = fpoint2D[1];
	J_Segment2->GetStartPoint(fpoint2D);
	J_startP.m_x = fpoint2D[0];
	J_startP.m_y = fpoint2D[1];
	J_Segment2->GetEndPoint(fpoint2D);
	J_endP.m_x = fpoint2D[0];
	J_endP.m_y = fpoint2D[1];
	//从CD,AC,AD做出三条直线
	pair1 = CalculateCrossPoint(J_startP, J_endP, I_startP, I_Segment1->GetLength());
	pair2 = CalculateCrossPoint(I_startP, J_startP, I_startP, I_Segment1->GetLength());
	pair3 = CalculateCrossPoint(I_startP, J_endP, I_startP, I_Segment1->GetLength());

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
	//这四个newEnd点均可以使得AB与CD解除交叉关系，我们选择向量和绝对值最小的
	//计算需要的四个向量中向量的length最小值选择这个向量
	Vector2D moveVector2D_1, moveVector2D_2, moveVector2D_3, moveVector2D_4;
	moveVector2D_1.SetXY(newEnd1.m_x - I_endP.m_x, newEnd1.m_y - I_endP.m_y);
	moveVector2D_2.SetXY(newEnd2.m_x - I_endP.m_x, newEnd2.m_y - I_endP.m_y);
	moveVector2D_3.SetXY(newEnd3.m_x - I_endP.m_x, newEnd3.m_y - I_endP.m_y);
	moveVector2D_4.SetXY(newEnd4.m_x - I_endP.m_x, newEnd4.m_y - I_endP.m_y);
	res.push_back(newEnd1);
	res.push_back(newEnd2);
	res.push_back(newEnd3);
	res.push_back(newEnd4);
	return res;
}
//=======================================================
//Function:从圆和一条直线相交得到两个交点
//Author:陈绩
//CreateTime:2022-12-19
//=======================================================
pair<Point2D, Point2D> LayoutConstraint_Crossing::CalculateCrossPoint(Point2D startP, Point2D endP, Point2D agvP, double len)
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
//Function:得到两个线段的叉积p1 p2| X |p1 p|
//Author:陈绩
//CreateTime:2023-02-07
//=======================================================
double LayoutConstraint_Crossing::GetCross(Point2D p, Point2D p1, Point2D p2)
{
	return  (p2.m_x - p1.m_x)*(p.m_y - p1.m_y) - (p2.m_y - p1.m_y)*(p.m_x - p1.m_x);
}
//=======================================================
//Function:判断两个向量之间夹角是顺时针还是逆时针
//Author:陈绩
//CreateTime:2022-12-19
//=======================================================
bool LayoutConstraint_Crossing::JudgeMoveDirectionVector2D(Vector2D& newVector2D, Vector2D& oldVector2D)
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
//Function:得到当前线束两个方向上的所有旋转向量，放入向量数组
//Author:陈绩
//CreateTime:2022-12-19
//=======================================================
bool LayoutConstraint_Crossing::CalculateVector2DBiasList(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointerList& SegmentList, int nIndex)
{
	WireHarnessSegmentPointer J_Segment;
	for (int j = 0; j < SegmentList.size(); j++)
	{
		J_Segment = SegmentList[j];
		if (I_Segment == J_Segment)
		{
			continue;
		}
		bool crossLine = LineCrossJudge(I_Segment, J_Segment);
		if (crossLine)
		{
			Point2D crossPoint2D;
			crossPoint2D = LineCrossPoint(I_Segment, J_Segment);
			m_ICrossNumber++;
			//单独计算两根线束调整的最优解，得到一个偏移向量和新的线束终点
			Point2D newEndP, oldStartP, oldEndP;//用于判断旋转方向
			double fpoint2D[2];//临时存储单个点的信息,用于初始化
			I_Segment->GetStartPoint(fpoint2D);
			oldStartP.m_x = fpoint2D[0];
			oldStartP.m_y = fpoint2D[1];
			I_Segment->GetEndPoint(fpoint2D);
			oldEndP.m_x = fpoint2D[0];
			oldEndP.m_y = fpoint2D[1];
			if (m_Vector2DBiasList_sideCount.find(nIndex) == m_Vector2DBiasList_sideCount.end())
			{
				m_fVector2DBias = CalcuateAngleBias(I_Segment, J_Segment, newEndP);
			}
			else
			{
				auto iter = m_Vector2DBiasList_sideCount.find(nIndex);
				bool direction = iter->second.first;
				m_fVector2DBias = CalcuateAngleBiasForOneDirection(I_Segment, J_Segment, direction, newEndP);
			}
			//原先I_Segment的向量，和旋转之后线束新的向量，用于判定旋转方向
			Vector2D oldVector2D, newVector2D;
			oldVector2D.SetXY(oldEndP.m_x - oldStartP.m_x, oldEndP.m_y - oldStartP.m_y);
			newVector2D.SetXY(newEndP.m_x - oldStartP.m_x, newEndP.m_y - oldStartP.m_y);

			//判断旋转方向然后添加到数组用于排序
			if ((GetCross(newEndP, oldStartP, oldEndP)) >= 0)
			{
				m_fVector2DBiasList_side1.emplace_back(m_fVector2DBias);
			}
			else
			{
				m_fVector2DBiasList_side2.emplace_back(m_fVector2DBias);
			}
		}
	}
	if ((m_fVector2DBiasList_side1.size()) >= (m_fVector2DBiasList_side2.size()))
	{
		return true;
	}
	else
	{
		return false;
	}
}

//================================================================================================================================
//Function:计算i线束依据与它相交的线束单独得出旋转向量，然后对比两个方向上那一边旋转解除的交叉最多，选择那个方向旋转最大的那个向量
//Author:陈绩
//CreateTime:2022-12-19
//================================================================================================================================
Vector2D LayoutConstraint_Crossing::CalculateVector2D(const WireHarnessSegmentPointer& I_Segment, const WireHarnessSegmentPointer& J_Segment,int nIndex, int nJndex)
{
	Vector2D res;
	if (I_Segment == NULL||J_Segment == NULL)
	{
		res.SetXY(0.0, 0.0);
	}
	bool crossLine = LineCrossJudge(I_Segment, J_Segment);
	if (crossLine)
	{
		m_ICrossNumber++;
		//单独计算两根线束调整的最优解，得到一个偏移向量和新的线束终点
		Point2D newEndP, oldStartP, oldEndP;//用于判断旋转方向
		double fpoint2D[2];//临时存储单个点的信息,用于初始化
		I_Segment->GetStartPoint(fpoint2D);
		oldStartP.m_x = fpoint2D[0];
		oldStartP.m_y = fpoint2D[1];
		I_Segment->GetEndPoint(fpoint2D);
		oldEndP.m_x = fpoint2D[0];
		oldEndP.m_y = fpoint2D[1];
		if (m_Vector2DBiasList_sideCount.find(nIndex) == m_Vector2DBiasList_sideCount.end())
		{
			m_fVector2DBias = CalcuateAngleBias(I_Segment, J_Segment, newEndP);
		}
		else
		{
			auto iter = m_Vector2DBiasList_sideCount.find(nIndex);
			bool direction = iter->second.first;
			m_fVector2DBias = CalcuateAngleBiasForOneDirection(I_Segment, J_Segment, direction, newEndP);
		}
		res = CalcuateAngleBias(I_Segment, J_Segment, newEndP);
	}
	else
	{
		res.SetXY(0.0, 0.0);
	}
		return res;
	
}
bool LayoutConstraint_Crossing::SetConfigurationForSpecialSegment(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList)
{
	return true;
}