#pragma once
#include"Point2D.h"
#include"vector"
#include<memory>
#include"RectangleBox.h"

class CEdgeList  //边列表
{
public:
	int m_iEndnum;
	double m_fDiameter;
	double m_fLength;
	CEdgeList()
	{
		m_iEndnum = 0;
		m_fDiameter = 0;
		m_fLength = 0;
	}
	CEdgeList(int endnum, double diameter, double length)
	{
		m_iEndnum = endnum;
		m_fDiameter = diameter;
		m_fLength = length;
	}
};

class EdgeIdentifying
{
public:
	double X;
	double Y;
	Point2D AbsolutePosition;
	vector<int> EdgeNodes;//所属的两个点（因为是边标注框）
	int AdjustType;//标识所能进行的调整
	int Direction; //标识的方向
};
class PointIdentifying
{
public:
	double X;
	double Y;
	Point2D AbsolutePosition;
	int Node;//所属的点
	int AdjustType;//标识所能进行的调整
	int Direction; //标识的方向
};

class CNode
{
public:
	CNode();
	~CNode();
	//设值
	void SetNum(int num);
	void SetCoord(Point2D p);
	void AddEdge(CEdgeList* edge);
	void SetType(int type);
	void AddRectangleBox(RectangleBox* rectangle);

	//取值
	int GetNum();
	Point2D GetCoord();
	CEdgeList* GetEdge(int nIndex);
	int GetType();
	RectangleBox* GetRectangleBox(int i);
	int GetRectangleNum();
	int GetEdgeNum();

private:
	Point2D m_Coord;
	std::vector<CEdgeList*> m_Edges;
	int m_nNum;
	int m_nType;
	std::vector<RectangleBox*> m_RectangleBoxList;
};
