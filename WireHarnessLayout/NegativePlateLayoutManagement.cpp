#include <stdio.h>
#include <algorithm>
#include <vector>
#include <math.h>
#include "globalfunctions.h"
#include "LayoutManagement.h"
#include "LayoutConstraint_Distance.h"
#include "LayoutConstraint_Angle.h"
#include "LayoutConstraint_Crossing.h"
#include "LayoutConstraint_Boardline.h"
#include "LayoutConstraint_Rectangle.h"
#include "MoveWireHarnessSegment.h"
#include "time.h"

#include "NegativePlateLayoutManagement.h"

CNegativePlateLayoutManagement::CNegativePlateLayoutManagement()
{
	m_NegativePlateSegmentList.clear();
	m_pNearestSuperiorSegmentList.clear();


}

CNegativePlateLayoutManagement::~CNegativePlateLayoutManagement()
{

}

//==========================================================
// Function：布局框架初始化后，对负线板整体进行内部线束调整
// Author：罗睿明
// Create Date: 2023-02-01
//==========================================================
bool CNegativePlateLayoutManagement::NegativePlateLayout(WireHarnessSegmentPointer pRoot)
{
	//1.初始化负线板
	if (!InitNegativePlate(pRoot))
	{
		return false;
	}
	//2.对负线板线束先行布局，获得内部布局结果
	if (!PerformNegativePlate())
	{
		return false;
	}
	//3.冻结布局好的负线板部分
	if (!FreezeAllNegativePlate())
	{
		return false;
	}

	return true;
}

//==================================
// Function：1.初始化负线板
// Author：罗睿明
// Create Date: 2023-02-02
//==================================
bool CNegativePlateLayoutManagement::InitNegativePlate(WireHarnessSegmentPointer pRoot)
{
	//预处理：按照甲方文件中的标识信息先给所有的负线板线束标志位m_nNegativePlateNum改为-2
	//1.1 找出各负线板的根节点，构建NearestSuperiorSegmentList列表
	if (!ChooseNegativePlateRootSegments(pRoot))
	{
		return false;
	}
	//1.2 按照分组给各负线板线束编号
	if (!NumberAllNegativePlateSegments())
	{
		return false;
	}
	//1.3 识别主干，设为0°并冻结
	if (!FreezeMainHarnessSegment())
	{
		return false;
	}
	return true;
}

//=============================================
// Function：1.1 从线束树中找出各负线板的根线束
// Author：罗睿明
// Create Date: 2023-02-02
//=============================================
bool CNegativePlateLayoutManagement::ChooseNegativePlateRootSegments(WireHarnessSegmentPointer pRoot)
{
	if (pRoot == NULL)
	{
		return false;
	}
	//visit部分：如果当前线束是普通线束且其第一个孩子线束为负线板线束，则其为该负线板的根线束
	if (pRoot->m_nNegativePlateNum == -1 && pRoot->GetChildrenCount() > 0)
	{
		if (pRoot->GetChild(0)->m_nNegativePlateNum == -2)
		{
			m_pNearestSuperiorSegmentList.push_back(pRoot);
		}
	}

	for (int i = 0; i < pRoot->GetChildrenCount(); i++)
	{
		WireHarnessSegmentPointer pChild;
		pChild = pRoot->GetChild(i);
		ChooseNegativePlateRootSegments(pChild);
	}
	return true;
}

//============================================
// Function：1.2 给所有的负线板线束按分组编号
// Author：罗睿明
// Create Date: 2023-02-03
//============================================
bool CNegativePlateLayoutManagement::NumberAllNegativePlateSegments()
{
	for (int i = 0; i < m_pNearestSuperiorSegmentList.size(); i++)
	{
		WireHarnessSegmentPointer pCurNegativePlateRoot = m_pNearestSuperiorSegmentList[i];
		if (!NumberThisNegativePlateSegments(pCurNegativePlateRoot, i))
		{
			return false;
		}
	}
	return true;
}

//=======================================
// Function：给所有的负线板线束按分组编号
// Author：罗睿明
// Create Date: 2023-02-03
//=======================================
bool CNegativePlateLayoutManagement::NumberThisNegativePlateSegments(WireHarnessSegmentPointer pCurNegativePlateRoot, int nIndex)
{
	if (pCurNegativePlateRoot == NULL)
	{
		return false;
	}
	//visit部分：按照分组编号给对应的负线板全体线束对应编号,并将所有负线板线束放入m_NegativePlateSegmentList列表中
	if (pCurNegativePlateRoot->m_nNegativePlateNum == -2)
	{
		pCurNegativePlateRoot->m_nNegativePlateNum = nIndex;
		m_NegativePlateSegmentList.push_back(pCurNegativePlateRoot);
	}

	for (int i = 0; i < pCurNegativePlateRoot->GetChildrenCount(); i++)
	{
		WireHarnessSegmentPointer pChild;
		pChild = pCurNegativePlateRoot->GetChild(i);
		NumberThisNegativePlateSegments(pChild, nIndex);
	}

	return true;
}

//===================================================
// Function：1.3 所有负线板中的主干线束标识frozen状态
// Author：罗睿明
// Create Date: 2023-02-01
//===================================================
bool CNegativePlateLayoutManagement::FreezeMainHarnessSegment()
{
	//当前仅考虑主干不分叉的情况
	// todo:
	for (int i = 0; i < m_pNearestSuperiorSegmentList.size(); i++)
	{
		if (!FreezeThisMainHarnessSegment(m_pNearestSuperiorSegmentList[i]))
		{
			return false;
		}
	}
	return true;
}

//===================================================
// Function：当前负线板中的主干线束标识frozen状态
// Author：罗睿明
// Create Date: 2023-02-03
//===================================================
bool CNegativePlateLayoutManagement::FreezeThisMainHarnessSegment(WireHarnessSegmentPointer pCurNegativePlateRoot)
{
	if (pCurNegativePlateRoot == NULL)
	{
		return false;
	}

	if (pCurNegativePlateRoot->GetChildrenCount() > 0 && pCurNegativePlateRoot->m_nNegativePlateNum != -1)
	{
		pCurNegativePlateRoot->SetAngle(0);
		pCurNegativePlateRoot->m_bfrozen = true;
	}

	for (int i = 0; i < pCurNegativePlateRoot->GetChildrenCount(); i++)
	{
		WireHarnessSegmentPointer pChild;
		pChild = pCurNegativePlateRoot->GetChild(i);
		FreezeThisMainHarnessSegment(pChild);
	}
	return true;
}

//===================================
// Function：2.负线板线束布局
// Author：罗睿明
// Create Date: 2023-02-01
//===================================
bool CNegativePlateLayoutManagement::PerformNegativePlate()
{
	//①先固定角度调整
	if (!PreAdjustAccordingToAngle())
	{
		return false;
	}
	//②负线板内部交叉现象暂时不处理
	//todo
	return true;
}

//==============================================
// Function：2.1 根据设定角度对负线板线束进行预调整
// Author：罗睿明
// Create Date: 2023-02-01
//==============================================
bool CNegativePlateLayoutManagement::PreAdjustAccordingToAngle()
{
	for (int i = 0; i < m_pNearestSuperiorSegmentList.size(); i++)
	{
		WireHarnessSegmentPointer pRoot = m_pNearestSuperiorSegmentList[i];
		if (!SetSubsequentAngles(pRoot))
		{
			continue;
		}
	}
	return true;
}

//===========================================
// Function：递归实现角度设置，得到初始解析解
// Author：罗睿明
// Create Date: 2023-02-01
//===========================================
bool CNegativePlateLayoutManagement::SetSubsequentAngles(WireHarnessSegmentPointer pRoot)
{
	if (NULL == pRoot && pRoot->GetChildrenCount() == 0)
	{
		return false;
	}

	//visit部分
	SetAllChildrenAngles(pRoot);

	for (int i = 0; i < pRoot->GetChildrenCount(); i++)
	{
		WireHarnessSegmentPointer pChild;
		pChild = pRoot->GetChild(i);
		SetSubsequentAngles(pChild);
	}
	return true;
}

//====================================================
// Function：当前线束的全部孩子线束按平衡布局设置角度
// Author：罗睿明
// Create Date: 2023-02-02
//====================================================
bool CNegativePlateLayoutManagement::SetAllChildrenAngles(WireHarnessSegmentPointer pSegment)
{
	int nCount = pSegment->GetChildrenCount();
	double fStandardAngle = PI / 6;
	//①按照孩子数计算需要给孩子设置的角度的角度列表（角度上下限为-PI/2，PI/2）
	vector<double> AngleList;
	for (int i = 0; i < nCount; i++)
	{
		double n = i + 1.0;
		double CurAngle = pow(-1, n) * (n - 0.5 + 0.5 * pow(-1, n)) / 2 * min(fStandardAngle, PI / (nCount - 1));//交错数列通项公式
		AngleList.push_back(CurAngle);
	}
	//②标记该线束孩子中是否有冻结的主干线束
	bool ifHaveMainHarnessSegment = false;
	int nIndex = -1;
	for (int i = 0; i < nCount; i++)
	{
		if (pSegment->GetChild(i)->m_bfrozen == true)
		{
			ifHaveMainHarnessSegment = true;
			nIndex = i;
		}
	}
	//③根据孩子中是否有冻结线束的标记分情况讨论
	if (ifHaveMainHarnessSegment == true)//(1)孩子中有主干线束，且已经被标记为0°被冻结了
	{
		for (int i = 0, k = 1; i < nCount; i++)
		{
			if (i == nIndex)
			{
				continue;
			}
			pSegment->GetChild(i)->SetAngle(AngleList[k]);
			k++;
		}
	}
	else         //(2)孩子中没有主干线束
	{
		for (int i = 0; i < nCount; i++)
		{
			pSegment->GetChild(i)->SetAngle(AngleList[i]);
		}
	}
	return true;
}

//====================================================
// Function：3.将已经布局好的所有负线板线束冻结
// Author：罗睿明
// Create Date: 2023-02-01
//====================================================
bool CNegativePlateLayoutManagement::FreezeAllNegativePlate()
{
	for (int i = 0; i < m_NegativePlateSegmentList.size(); i++)
	{
		m_NegativePlateSegmentList[i]->m_bfrozen = true;
	}
	return true;
}

//====================================================
// Function：4.处理负线板内部矩形框交叉干涉问题
// Author：罗睿明
// Create Date: 2023-04-10
//====================================================
bool CNegativePlateLayoutManagement::HandleAllRectangleInsideCross()
{
	//判断是否存在没有矩形框的负线板末端线束段，如果不满足要求，直接退出
	for (int nCount = 0; nCount < m_NegativePlateSegmentList.size(); nCount++)
	{
		if (m_NegativePlateSegmentList[nCount]->GetChildrenCount() == 0 && m_NegativePlateSegmentList[nCount]->GetRectangleNum() == 0)
		{
			return false;
		}
	}

	//第一步，所有的负线板末端标识框（不包括连接器）整体后移
	if (!HandleLine2RectangleCross())
	{
		return false;
	}

	//第二步，判断是否需要重新布局，如果需要则按照一字排开逻辑布局
	for (int nGroup = 0; nGroup < m_pNearestSuperiorSegmentList.size(); nGroup++)//每组负线板分别单独处理
	{
		WireHarnessSegmentPointerList SegmentList_up, SegmentList_down, SegmentList_middle;  //middle中少一个叶子线束
		WireHarnessSegmentPointer pRoot = m_pNearestSuperiorSegmentList[nGroup];
		DivideNegativePlateSegments2ThreeParts(pRoot, SegmentList_up, SegmentList_down, SegmentList_middle);

		double fWidth = 0.0;
		double MinMainHarnessSegmentLength = 0.0;
		if (JudgeIfNeedReLayout(SegmentList_up, SegmentList_down, SegmentList_middle, MinMainHarnessSegmentLength, fWidth))
		{
			ReLayoutRectangle(SegmentList_up, SegmentList_middle);
			ReLayoutRectangle(SegmentList_down, SegmentList_middle);
		}
	}

	return true;
}

//==================================================================================
// Function：所有的负线板末端标识框（不包括连接器）整体后移，保证与所在线束段不交叉
// Author：罗睿明
// Create Date: 2023-06-29
//===================================================================================
bool CNegativePlateLayoutManagement::HandleLine2RectangleCross()
{
	for (int nCount = 0; nCount < m_NegativePlateSegmentList.size(); nCount++)
	{
		if (m_NegativePlateSegmentList[nCount]->GetChildrenCount() == 0)//末端线束段
		{
			RectangleBox* CurRectangle = m_NegativePlateSegmentList[nCount]->GetRectangleBox(0);
			double newX = m_NegativePlateSegmentList[nCount]->GetLength() + CurRectangle->GetRectangleBoxLengthX() / 2 + 10.0;
			double newY = 0.0;
			CurRectangle->SetCoordinateToWireHarnessSegment(Point2D(newX, newY));
			double StartPoint[2];
			m_NegativePlateSegmentList[nCount]->GetStartPoint(StartPoint);
			CurRectangle->UpDateExtraData(Point2D(StartPoint[0], StartPoint[1]), m_NegativePlateSegmentList[nCount]->GetAngleToXAxis());
		}
	}
	return true;
}

//====================================================
// Function：将本负线板线束段分为三部分，分别存储起来
// Author：罗睿明
// Create Date: 2023-04-12
//====================================================
bool CNegativePlateLayoutManagement::DivideNegativePlateSegments2ThreeParts(WireHarnessSegmentPointer pCurNegativePlateRoot, WireHarnessSegmentPointerList& SegmentList_up, WireHarnessSegmentPointerList& SegmentList_down, WireHarnessSegmentPointerList& SegmentList_middle)
{
	if (pCurNegativePlateRoot == NULL)
	{
		return false;
	}

	if (fabs(pCurNegativePlateRoot->GetAngle()) < 1.0e-5 && pCurNegativePlateRoot->m_nNegativePlateNum >= 0 && pCurNegativePlateRoot->GetChildrenCount() > 0)
	{
		SegmentList_middle.push_back(pCurNegativePlateRoot);
	}
	for (int i = 0; i < pCurNegativePlateRoot->GetChildrenCount(); i++)
	{
		if (fabs(pCurNegativePlateRoot->GetChild(i)->GetAngle() - PI / 6) < 1.0e-5)
		{
			SegmentList_up.push_back(pCurNegativePlateRoot->GetChild(i));
		}
		if (fabs(pCurNegativePlateRoot->GetChild(i)->GetAngle() + PI / 6) < 1.0e-5)
		{
			SegmentList_down.push_back(pCurNegativePlateRoot->GetChild(i));
		}
	}

	for (int i = 0; i < pCurNegativePlateRoot->GetChildrenCount(); i++)
	{
		WireHarnessSegmentPointer pChild;
		pChild = pCurNegativePlateRoot->GetChild(i);
		if (fabs(pChild->GetAngle()) < 1.0e-5)
		{
			DivideNegativePlateSegments2ThreeParts(pChild, SegmentList_up, SegmentList_down, SegmentList_middle);
		}
	}
	return true;
}

//=======================================================
// Function：判断是否需要对本负线板的矩形框进行重新布局
// Author：罗睿明
// Create Date: 2023-04-12
//=======================================================
bool CNegativePlateLayoutManagement::JudgeIfNeedReLayout(WireHarnessSegmentPointerList SegmentList_up, WireHarnessSegmentPointerList SegmentList_down, WireHarnessSegmentPointerList SegmentList_middle, double fMinMainHarnessSegmentLength, double fMaxWidth)
{
	//(1)找到SegmentList_middle中最短的线束段
	fMinMainHarnessSegmentLength = 99999.0;
	for (int i = 0; i < SegmentList_middle.size(); i++)
	{
		if (SegmentList_middle[i]->GetChildrenCount() == 0)
		{
			continue;
		}
		if (SegmentList_middle[i]->GetLength() < fMinMainHarnessSegmentLength)
		{
			fMinMainHarnessSegmentLength = SegmentList_middle[i]->GetLength();
		}
	}
	//(2)找到两边线束段中最宽的矩形框
	fMaxWidth = 0.0;
	for (int i = 0; i < SegmentList_up.size(); i++)
	{
		if (SegmentList_up[i]->GetRectangleBox(0)->GetRectangleBoxLengthY() > fMaxWidth)
		{
			fMaxWidth = SegmentList_up[i]->GetRectangleBox(0)->GetRectangleBoxLengthY();
		}
	}
	for (int i = 0; i < SegmentList_down.size(); i++)
	{
		if (SegmentList_down[i]->GetRectangleBox(0)->GetRectangleBoxLengthY() > fMaxWidth)
		{
			fMaxWidth = SegmentList_down[i]->GetRectangleBox(0)->GetRectangleBoxLengthY();
		}
	}
	//(3)判断
	if (fMinMainHarnessSegmentLength * sin(PI / 6) < fMaxWidth)
	{
		return true;
	}
	else
	{
		return false;
	}
}

//============================================
// Function：对本负线板的矩形框进行重新布局
// Author：罗睿明
// Create Date: 2023-04-12
//============================================
bool CNegativePlateLayoutManagement::ReLayoutRectangle(WireHarnessSegmentPointerList& SegmentList_OneSide, WireHarnessSegmentPointerList SegmentList_middle)
{
	if (SegmentList_OneSide.size() == 0)
	{
		return false;
	}

	if (fabs(SegmentList_OneSide[0]->GetAngle() - PI / 6) < 1.0e-5)
	{
		double newX, newY;
		double gap = 0;
		for (int i = 1; i < SegmentList_OneSide.size(); i++)
		{
			RectangleBox* LastRectangle = SegmentList_OneSide[i - 1]->GetRectangleBox(0);
			RectangleBox* CurRectangle = SegmentList_OneSide[i]->GetRectangleBox(0);
			double fWidthOfRectangle = CurRectangle->GetRectangleBoxLengthY() / 2 + LastRectangle->GetRectangleBoxLengthY() / 2;
			gap += fWidthOfRectangle - SegmentList_middle[i - 1]->GetLength() * sin(PI / 6);
			//重新设置相对坐标
			Point2D OldRelativeCoordinate = CurRectangle->GetCoordinateToWireHarnessSegment();
			newX = OldRelativeCoordinate.m_x + gap * tan(PI / 3);
			newY = OldRelativeCoordinate.m_y - gap;
			CurRectangle->SetCoordinateToWireHarnessSegment(Point2D(newX, newY));
			//更新矩形框信息
			double StartPoint[2];
			SegmentList_OneSide[i]->GetStartPoint(StartPoint);
			CurRectangle->UpDateExtraData(Point2D(StartPoint[0], StartPoint[1]), SegmentList_OneSide[i]->GetAngleToXAxis());
		}
	}

	if (fabs(SegmentList_OneSide[0]->GetAngle() + PI / 6) < 1.0e-5)
	{
		double newX, newY;
		double gap = 0;
		for (int i = 1; i < SegmentList_OneSide.size(); i++)
		{
			RectangleBox* LastRectangle = SegmentList_OneSide[i - 1]->GetRectangleBox(0);
			RectangleBox* CurRectangle = SegmentList_OneSide[i]->GetRectangleBox(0);
			double fWidthOfRectangle = CurRectangle->GetRectangleBoxLengthY() / 2 + LastRectangle->GetRectangleBoxLengthY() / 2;
			gap += fWidthOfRectangle - SegmentList_middle[i - 1]->GetLength() * sin(PI / 6);
			//重新设置相对坐标
			Point2D OldRelativeCoordinate = CurRectangle->GetCoordinateToWireHarnessSegment();
			newX = OldRelativeCoordinate.m_x + gap * tan(PI / 3);
			newY = OldRelativeCoordinate.m_y + gap;
			CurRectangle->SetCoordinateToWireHarnessSegment(Point2D(newX, newY));
			//更新矩形框信息
			double StartPoint[2];
			SegmentList_OneSide[i]->GetStartPoint(StartPoint);
			CurRectangle->UpDateExtraData(Point2D(StartPoint[0], StartPoint[1]), SegmentList_OneSide[i]->GetAngleToXAxis());
		}
	}
	return true;
}