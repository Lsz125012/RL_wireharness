#include "MoveWireHarnessSegment.h"
#include "math.h"

namespace MoveWireHarnessSegement
{
	//=======================================================
	//Function:移动总框架
	//Author:高景一
	//CreateTime:2022-12-31
	//=======================================================
	bool Move(WireHarnessSegmentPointer& pSegment, WireHarnessSegmentPointerList& segmentList, Vector2D MovementVector2D, double alpha)
	{
		if (NULL == pSegment)
		{
			return false;
		}

		double newEndPtIndicator[2];
		pSegment->GetEndPoint(newEndPtIndicator);
		newEndPtIndicator[0] += MovementVector2D.X();
		newEndPtIndicator[1] += MovementVector2D.Y();

		if (!new_MoveWireHarnessSegementEndPoint(pSegment, newEndPtIndicator[0], newEndPtIndicator[1], alpha, segmentList))
		{
			return false;
		}
		
		return true;
	}

	/*******************************************************/
	//Function: 把线束的终点移动到目标位置
	//Paramters:
	//   pSegement: 线束指针；
	//   x, y:      目标位置；
	//   alpha    : 控制参数；
	/*******************************************************/
	bool new_MoveWireHarnessSegementEndPoint(WireHarnessSegmentPointer& pSegment, double x, double y, double alpha, WireHarnessSegmentPointerList& segmentList)
	{
		if (fabs(alpha) > 1.0e-5)
		{
			double deltaX, deltaY;
			double endPoint[2];
			pSegment->GetEndPoint(endPoint);
			deltaX = x - endPoint[0];
			deltaY = y - endPoint[1];
			if (fabs(deltaX) < 1.0e-5 && fabs(deltaY) < 1.0e-5) //不需要调整；
			{
				return true;
			}
			if (pSegment->GetParent() != NULL) //向上传递；
			{
				pSegment->GetParent()->GetEndPoint(endPoint);
				double ParrentX = 0.0;
				double ParrentY = 0.0;
				if (!(pSegment->GetParent()->m_bfrozen))
				{
					ParrentX = endPoint[0] + deltaX * alpha;
					ParrentY = endPoint[1] + deltaY * alpha;
				}
				else
				{
					ParrentX = endPoint[0] + deltaX * 0;
					ParrentY = endPoint[1] + deltaY * 0;
				}
				WireHarnessSegmentPointer pParent = pSegment->GetParent();

				new_MoveWireHarnessSegementEndPoint(pParent, ParrentX, ParrentY, alpha, segmentList);//递归；	
			}
		}
		old_MoveWireHarnessSegementEndPoint(pSegment, x, y, segmentList);  //现在的Move代码；
	}

	/*******************************************************/
	//Function:向后调整终点函数
	//Author:高景一
	//CreateTime:2023-2-1
	/*******************************************************/
	bool old_MoveWireHarnessSegementEndPoint(WireHarnessSegmentPointer& pSegment, double x, double y, WireHarnessSegmentPointerList& segmentList)
	{
		if (NULL == pSegment)
		{
			return false;
		}

		double newEndPtIndicator[2];
		pSegment->GetEndPoint(newEndPtIndicator);
		newEndPtIndicator[0] = x;
		newEndPtIndicator[1] = y;

		//第二步，存储旧的终点信息
		vector<Point2D> OldEndPositionArray;
		PreStore(OldEndPositionArray, segmentList);


		if (!MoveEndPoint(pSegment, segmentList, newEndPtIndicator, OldEndPositionArray, -1))
		{
			return false;
		}
		return true;

	}

	//=======================================================
	//Function:根据dstEndPt改变当前线束的终点；
	//Author:高景一
	//CreateTime:2022-12-31
	//=======================================================
	bool MoveEndPoint(WireHarnessSegmentPointer& pSegment, WireHarnessSegmentPointerList& segmentList, double newEndPtIndicator[], vector<Point2D> OldEndPositionArray, int nIndex)
	{
		if (NULL == pSegment)
		{
			return false;
		}
		double newEndPt[2];//当前线束的终点
		if (nIndex == -1)//首位线束特殊性
		{
			double newAngle = pSegment->GetAngle();
			//冻结标识位判断
			if (!pSegment->m_bfrozen)
			{
				double oldEndPt[2];
				pSegment->GetEndPoint(oldEndPt);
				if (!CalculateAngleByGivenEndPt(pSegment, newEndPtIndicator, newAngle, oldEndPt))
				{
					return false;
				}
			}/*
			cout << "移动前：" << pSegment->GetAngle();
			cout << "移动后：" << newAngle;*/
			pSegment->SetAngle(newAngle);
		}
		pSegment->GetEndPoint(newEndPt);

		for (int i = 0; i < pSegment->GetChildrenCount(); i++)
		{
			WireHarnessSegmentPointer pChild;
			pChild = pSegment->GetChild(i);
			for (int j = 0; j < segmentList.size(); j++)//寻找对应下标nIndex，方面后续取出对应线束段旧终点
			{
				if (pChild == segmentList[j])
				{
					nIndex = j;
				}
			}
			//新起点newEndPt
			MoveStartPoint(pChild, segmentList, newEndPt, OldEndPositionArray, nIndex); //递归；
		}
		return true;
	}

	//=======================================================
	//Function:移动起点
	//Author:高景一
	//CreateTime:2022-12-31
	//=======================================================
	bool MoveStartPoint(WireHarnessSegmentPointer& pSegment, WireHarnessSegmentPointerList& segmentList, double newStartPt[], vector<Point2D> OldEndPositionArray, int nIndex)
	{
		if (NULL == pSegment)
		{
			return false;
		}
		double newEndPt[2];
		if (!pSegment->m_bfrozen)
		{
			//用新起点和旧重点计算
			double oldEndPt[2];
			Point2D OldEndPosition = OldEndPositionArray[nIndex];
			oldEndPt[0] = OldEndPosition.m_x;
			oldEndPt[1] = OldEndPosition.m_y;
			if (!CalculateEndPtByGivenStartPt(pSegment, newStartPt, oldEndPt))
			{
				return false;
			}
			newEndPt[0] = oldEndPt[0];
			newEndPt[1] = oldEndPt[1];
		}
		else
		{
			pSegment->GetEndPoint(newEndPt);
		}
		if (!MoveEndPoint(pSegment, segmentList, newEndPt, OldEndPositionArray, nIndex))
		{
			return false;//递归；
		}

		return true;
	}

	//=======================================================
	//Function:计算角度AOB（-PI,PI]， 向量OB旋转到OA的角度；
	//Author:高景一
	//CreateTime:2022-12-31
	//=======================================================
	double CalculateAngleAOB(double PtA[2], double PtO[2], double PtB[2])
	{
		Vector2D OA(PtA[0] - PtO[0], PtA[1] - PtO[1]);
		Vector2D OB(PtB[0] - PtO[0], PtB[1] - PtO[1]);

		double deltaAngle = OA.angle() - OB.angle();
		if (deltaAngle > PI)
		{
			deltaAngle -= 2 * PI;
		}
		if (deltaAngle < -PI)
		{
			deltaAngle += 2 * PI;
		}
		return deltaAngle;
	}

	//=======================================================
	//Function:根据新终点算夹角
	//Author:高景一
	//CreateTime:2022-12-31
	//=======================================================
	bool CalculateAngleByGivenEndPt(WireHarnessSegmentPointer& pSegment, double newEndPt[], double& newAngle, double oldEndPt[])
	{
		if (NULL == pSegment)
		{
			return false;
		}
		//此时的起点为新起点
		double nowStartPtIndicator[2];
		pSegment->GetStartPoint(nowStartPtIndicator);
		double circlesRadius = pSegment->GetLength();
		//通过delta角来计算新角
		double deltaAngle = CalculateAngleAOB(newEndPt, nowStartPtIndicator, oldEndPt);
		newAngle += deltaAngle;
		return true;
	}

	//=======================================================
	//Function:根据起点算新终点
	//Author:高景一
	//CreateTime:2022-12-31
	//=======================================================
	bool CalculateEndPtByGivenStartPt(WireHarnessSegmentPointer& pSegment, double newStartPt[], double newEndPt[])
	{
		double Exper = atan2(newEndPt[1] - newStartPt[1], newEndPt[0] - newStartPt[0]);
		double PaAngle = pSegment->GetParent()->GetAngleToXAxis();
		double Rela = Exper - PaAngle;
		if (Rela > PI)
		{
			Rela -= 2 * PI;
		}
		if (Rela < -PI)
		{
			Rela += 2 * PI;
		}
		double oldAngle = pSegment->GetAngle();
		pSegment->SetAngle(Rela);
		pSegment->GetEndPoint(newEndPt);
		return true;
	}

	//===================================================================
	// Function：预先存储旧的终点位置作为缓存量，避免调整后更新完无法获取
	// Author：罗睿明
	// Create Time：2023-01-11
	//===================================================================
	bool PreStore(vector<Point2D>& OldEndPositionArray, WireHarnessSegmentPointerList segmentList)
	{
		OldEndPositionArray.clear();
		for (int i = 0; i < segmentList.size(); i++)
		{
			double CurPoint[2];
			segmentList[i]->GetEndPoint(CurPoint);
			Point2D OldEndPosition(CurPoint[0], CurPoint[1]);
			OldEndPositionArray.push_back(OldEndPosition);
		}
		return true;
	}
}