#include "WireHarnessSegment.h"

/*******************************************************
Function: Default constructor;

Author : Luo Yuetong
Date   : 2022-11-04
*******************************************************/
CWireHarnessSegment::CWireHarnessSegment()
{
	m_fAngle = 0;
	m_fLength = 0;
	m_fRadius = 1;
	m_pParent = NULL;
	m_bfrozen = false;
	m_direction = 0;
	m_nNegativePlateNum = -1;
	m_bIfSecondMainHarness = false;
	newY = 0.0;
	//辅助数据；
	m_children.clear();   //清空孩子列表；
	m_bModified = true;
	UpDateAuxData();
}

void CWireHarnessSegment::AddRectangleBox(RectangleBox *rectangle)
{
	m_RectangleBoxList.push_back(rectangle);
}

RectangleBox* CWireHarnessSegment::GetRectangleBox(int i)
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
int CWireHarnessSegment::GetRectangleNum()
{
	return m_RectangleBoxList.size();
}

CWireHarnessSegment::CWireHarnessSegment(double fLength, double fRadius, double fAngle)
{
	m_fAngle = fAngle;
	m_fLength = fLength;
	m_fRadius = fRadius;
	m_pParent = NULL;
	m_bfrozen = false;
	m_direction = 0;
	m_nNegativePlateNum = -1;
	m_bIfSecondMainHarness = false;
	newY = 0.0;

	m_children.clear();   //清空孩子列表；
	m_bModified = true;
	UpDateAuxData();
}

CWireHarnessSegment::~CWireHarnessSegment()
{
}

bool CWireHarnessSegment::IsLeaf()
{
	if (m_children.size() == 0)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void CWireHarnessSegment::SetLength(double fLength)
{
	if (fLength > 0)
	{
		m_fLength = fLength;
		SetModifiedFlag();
	}
	return;
}

void CWireHarnessSegment::SetAngle(double fAngle)
{
	if ((fAngle >= -PI) && (fAngle <= PI)) //错误修改
	{
		m_fAngle = fAngle;
		SetModifiedFlag();
	}
	return;
}

void CWireHarnessSegment::SetRadius(double fRadius)
{
	if (fRadius > 0)
	{
		m_fRadius = fRadius;
	}
}

void CWireHarnessSegment::AddChild(std::shared_ptr<CWireHarnessSegment> pNewChild)
{
	if (pNewChild != NULL)
	{
		m_children.push_back(pNewChild);
	}
}

double CWireHarnessSegment::GetLength()
{
	return m_fLength;
}

double CWireHarnessSegment::GetAngle()
{
	return m_fAngle;
}

double CWireHarnessSegment::GetRadius()
{
	return m_fRadius;
}

int CWireHarnessSegment::GetChildrenCount()
{
	return int(m_children.size());
}

std::shared_ptr<CWireHarnessSegment> CWireHarnessSegment::GetChild(int nIndex)
{
	if ((nIndex >= 0) && (nIndex < m_children.size())) //越界
	{
		return m_children[nIndex];
	}
	else
	{
		return NULL;
	}
}

void CWireHarnessSegment::SetParent(std::shared_ptr<CWireHarnessSegment> pParent)
{
	m_pParent = pParent;
	SetModifiedFlag();
}

std::shared_ptr<CWireHarnessSegment> CWireHarnessSegment::GetParent()
{
	return m_pParent;
}

double CWireHarnessSegment::GetAngleToXAxis()
{
	if (m_bModified)
	{
		UpDateAuxData();
	}
	return m_fAngleToXAxis;
}

void CWireHarnessSegment::GetStartPoint(double StartPoint[])
{
	if (m_bModified)
	{
		UpDateAuxData();
	}
	StartPoint[0] = m_fStartPoint[0];
	StartPoint[1] = m_fStartPoint[1];
	return;
}

void CWireHarnessSegment::GetEndPoint(double endPoint[])
{
	if (m_bModified)
	{
		UpDateAuxData();
	}
	endPoint[0] = m_fEndPoint[0];
	endPoint[1] = m_fEndPoint[1];
	return;
}

void CWireHarnessSegment::UpDateAuxData()
{
	if (!m_bModified)
	{
		return;
	}
	//begin to update auxilary data
	if (NULL == m_pParent)
	{
		m_fAngleToXAxis = m_fAngle;
		m_fStartPoint[0] = 0.0;
		m_fStartPoint[1] = newY;
	}
	else
	{
		m_fAngleToXAxis = m_pParent->GetAngleToXAxis() + m_fAngle;
		if (m_fAngleToXAxis > PI)
		{
			m_fAngleToXAxis = m_fAngleToXAxis - 2 * PI;
		}
		if (m_fAngleToXAxis < -PI)
		{
			m_fAngleToXAxis = m_fAngleToXAxis + 2 * PI;
		}
		m_pParent->GetEndPoint(m_fStartPoint);
	}
	m_fEndPoint[0] = m_fStartPoint[0] + m_fLength * cos(m_fAngleToXAxis);
	m_fEndPoint[1] = m_fStartPoint[1] + m_fLength * sin(m_fAngleToXAxis);
	UpdataAllRectangle();
	m_bModified = false; //改变标志，说明数据已经是最新的了；
	return;
}

void CWireHarnessSegment::UpdataAllRectangle()
{
	Point2D startP;
	startP.m_x = m_fStartPoint[0];
	startP.m_y = m_fStartPoint[1];
	for (int i = 0; i < m_RectangleBoxList.size(); i++)
	{
		m_RectangleBoxList[i]->UpDateExtraData(startP, m_fAngleToXAxis);
	}
}

int CWireHarnessSegment::getSegmentId()
{
	return segmentId;
}

bool CWireHarnessSegment::setSegmentId(int id)
{
	this->segmentId = id;
	return true;
}

int CWireHarnessSegment::GetStartNodeNum()
{
	return m_nStartNodeNum;
}

int CWireHarnessSegment::GetEndNodeNum()
{
	return m_nEndNodeNum;
}

void CWireHarnessSegment::SetStartNodeNum(int n)
{
	m_nStartNodeNum = n;
}

void CWireHarnessSegment::SetEndNodeNum(int n)
{
	m_nEndNodeNum = n;
}

void CWireHarnessSegment::SetMaxAllowedAngle(double MaxAlloweAngle)
{
	m_fMaxAllowedAngle = MaxAlloweAngle;
}

void CWireHarnessSegment::SetDesiredAngle(double DesiredAngle)
{
	m_fDesiredAngle = DesiredAngle;
}
void CWireHarnessSegment::SetMinAllowedDist(double MinAllowedDist)
{
	m_fMinAllowedDist = MinAllowedDist;
}
void CWireHarnessSegment::SetDesireDist(double DesiredDist)
{
	m_fDesiredDist = DesiredDist;
}
void CWireHarnessSegment::SetAngleWeight(double AngleWight)
{
	m_fAngleWeight = AngleWight;
}
void CWireHarnessSegment::SetDistanceWeight(double DistanceWeight)
{
	m_fDistanceWeight = DistanceWeight;
}
void CWireHarnessSegment::SetCrossWeight(double CrossWeight)
{
	m_fCrossingWeight = CrossWeight;
}
void CWireHarnessSegment::SetBoardlineWeight(double BoardlineWeight)
{
	m_fBoardlineWeight = BoardlineWeight;
}
double CWireHarnessSegment::GetMaxAllowedAngle()
{
	return m_fMaxAllowedAngle;
}
double CWireHarnessSegment::GetDesiredAngle()
{
	return m_fDesiredAngle;
}
double CWireHarnessSegment::GetMinAllowedDist()
{
	return m_fMinAllowedDist;
}
double CWireHarnessSegment::GetDesireDist()
{
	return m_fDesiredDist;
}
double CWireHarnessSegment::GetAngleWeight()
{
	return m_fAngleWeight;
}
double CWireHarnessSegment::GetDistanceWeight()
{
	return m_fDistanceWeight;
}
double CWireHarnessSegment::GetCrossWeight()
{
	return m_fCrossingWeight;
}
double CWireHarnessSegment::GetBoardlineWeight()
{
	return m_fBoardlineWeight;
}

void CWireHarnessSegment::SetModifiedFlag()
{
	m_bModified = true;
	std::shared_ptr<CWireHarnessSegment> pChild;
	for (int i = 0; i < this->GetChildrenCount(); i++)
	{
		pChild = GetChild(i);
		pChild->SetModifiedFlag();
	}
}
void CWireHarnessSegment::SetQuadrant()
{
	if (0 <= m_fAngleToXAxis && m_fAngleToXAxis < PI / 2)
	{
		m_nQuadrant = 1;
	}
	else if (PI / 2 <= m_fAngleToXAxis && m_fAngleToXAxis <= PI)
	{
		m_nQuadrant = 2;
	}
	else if (-PI <= m_fAngleToXAxis && m_fAngleToXAxis < -PI / 2)
	{
		m_nQuadrant = 3;
	}
	else
	{
		m_nQuadrant = 4;
	}

}
int CWireHarnessSegment::GetQuadrant()
{
	return m_nQuadrant;
}

int CWireHarnessSegment::GetDepth()
{
	return m_nDepth;
}

void CWireHarnessSegment::SetDepth(double Depth)
{
	m_nDepth = Depth;
}

void CWireHarnessSegment::SetMainHarnessY(double fNewY)
{
	newY = fNewY;
	SetModifiedFlag();
}

double CWireHarnessSegment::GetMainHarnessY()
{
	return newY;
}