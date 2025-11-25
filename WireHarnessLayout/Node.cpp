#include"Node.h"

CNode::CNode()
{
	m_nNum = 0;
	m_Coord = Point2D(0.0, 0.0);
	m_Edges.clear();
	m_nType = -1;
	m_RectangleBoxList.clear();
}

CNode::~CNode()
{
	m_Edges.clear();
	m_RectangleBoxList.clear();
}

void CNode::SetNum(int num)
{
	if (num >= 0)
	{
		m_nNum = num;
	}
}

void CNode::SetCoord(Point2D p)
{
	m_Coord = p;
}

void CNode::AddEdge(CEdgeList* edge)
{
	if (edge != NULL)
	{
		m_Edges.push_back(edge);
	}
}

void CNode::SetType(int type)
{
	if (type >= 0 && type <= 3)
	{
		m_nType = type;
	}
}

int CNode::GetNum()
{
	return m_nNum;
}

Point2D CNode::GetCoord()
{
	return m_Coord;
}

CEdgeList* CNode::GetEdge(int nIndex)
{
	if ((nIndex >= 0) && (nIndex < m_Edges.size())) //²»Ô½½ç
	{
		return m_Edges[nIndex];
	}
	else
		return NULL;

}

int CNode::GetType()
{
	return m_nType;
}

int CNode::GetEdgeNum()
{
	return m_Edges.size();
}

void CNode::AddRectangleBox(RectangleBox* rectangle)
{
	if (rectangle != NULL)
	{
		m_RectangleBoxList.push_back(rectangle);
	}
}

RectangleBox* CNode::GetRectangleBox(int i)
{
	if (i < m_RectangleBoxList.size())
	{
		return m_RectangleBoxList[i];
	}
	else
	{
		return nullptr;
	}
}

int CNode::GetRectangleNum()
{
	return m_RectangleBoxList.size();
}