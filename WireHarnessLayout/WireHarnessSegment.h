#pragma once

#include <vector>
#include <iostream>
#include <memory>
#include <fstream>
#include "globalfunctions.h"
#include "RectangleBox.h"
#include <map>
using namespace std;

class SpecialListConfiguration
{
public:
	double m_fMinAllowedDist;
	double m_fDesiredDist;
};

class CWireHarnessSegment
{
public:
	CWireHarnessSegment();
	CWireHarnessSegment(double fLength, double fRadius, double fAngle);
	~CWireHarnessSegment();
public:
	bool IsLeaf();
public:
	void SetLength(double fLength);
	void SetAngle(double fAngle);
	void SetRadius(double fRadius);
	void AddChild(std::shared_ptr<CWireHarnessSegment> pNewChild);
	void SetParent(std::shared_ptr<CWireHarnessSegment> pParent);
	double GetLength();
	double GetAngle();
	double GetRadius();
	std::shared_ptr<CWireHarnessSegment> GetParent();
	int GetChildrenCount();
	std::shared_ptr<CWireHarnessSegment> GetChild(int iIndex);
	void SetQuadrant();
	int  GetQuadrant();
public:
	double GetAngleToXAxis();
	void UpDateAuxData(); //刷新辅助数据；
	void SetModifiedFlag();//更新当前结点和子孙结点线束标志位
	void GetStartPoint(double fStartPoint[]);
	void GetEndPoint(double fEndPoint[]);
	void AddRectangleBox(RectangleBox *rectangle);
	RectangleBox* GetRectangleBox(int i);
	int GetRectangleNum();//得到线束中矩形框的数量
	void UpdataAllRectangle();//刷新矩形框数据
private:
	double m_fLength;
	double m_fAngle;
	double m_fRadius;
private:
	std::vector<std::shared_ptr<CWireHarnessSegment>> m_children;   //后续替换使用smart pointer;
	std::shared_ptr<CWireHarnessSegment> m_pParent;
	std::vector<RectangleBox*> m_RectangleBoxList;//当前线束需要留有的矩形框的数组
private:  //辅助数据；
	bool   m_bModified;      //记录子上次刷新
	int    m_nQuadrant;      //记录当前象限
	double m_fAngleToXAxis;  //相对于X轴的夹角；是所有祖先节点夹角的和；
	double m_fStartPoint[2];
	double m_fEndPoint[2];

public://用于记录是否是异常线束:true代表合理，false代表破坏了约束条件
	bool m_status_distance;
	bool m_status_cross;
	bool m_status_angle;
	//刘世钊加
	bool m_status_boardline;

	//刘世钊加
	int segmentId;

public:
	int getSegmentId();
	bool setSegmentId(int id);

public:
	bool m_bfrozen;//用于记录当前线束是否为frozen状态
	int m_direction;
	int m_nNegativePlateNum;//用来区分负线板线束和常规线束
	bool m_bIfSecondMainHarness;//true为次级主干

public://json解析额外增加函数
	int GetStartNodeNum();
	int GetEndNodeNum();
	void SetStartNodeNum(int n);
	void SetEndNodeNum(int n);
public://设置对于约束的范围和权重参数
	void SetMaxAllowedAngle(double MaxAlloweAngle);
	void SetDesiredAngle(double DesiredAngle);
	void SetMinAllowedDist(double MinAllowedDist);
	void SetDesireDist(double DesiredDist);
	void SetAngleWeight(double AngleWeight);
	void SetDistanceWeight(double DistanceWeight);
	void SetCrossWeight(double CrossWeight);
	void SetBoardlineWeight(double BoardlineWeight);
	double GetMaxAllowedAngle();
	double GetDesiredAngle();
	double GetMinAllowedDist();
	double GetDesireDist();
	double GetAngleWeight();
	double GetDistanceWeight();
	double GetCrossWeight();
	double GetBoardlineWeight();
private://json解析额外增加起点终点的编号
	int m_nStartNodeNum;
	int m_nEndNodeNum;
private://对于约束的范围和权重参数
	double m_fMaxAllowedAngle;          //允许出现的最大角度；(Hard Constraint):
	double m_fDesiredAngle;             //小于m_fMaxAllowedAngle，在条件允许的情况下，调整到这个角度；(SoftConstraint)
	double m_fMinAllowedDist;
	double m_fDesiredDist;              //小于m_fMaxAllowedAngle，在条件允许的情况下，调整到这个角度；(SoftConstraint)
	double m_fAngleWeight;              //线束自身的角度权重
	double m_fDistanceWeight;           //线束自身的距离权重
	double m_fCrossingWeight;
	double m_fBoardlineWeight;
public:
	map<int, SpecialListConfiguration*> m_SpecialListSegmentList;

	//========次级主干处理========
private:
	int m_nDepth;        //相对于主干线束的深度
public:
	int GetDepth();
	void SetDepth(double Depth);

	//========平移策略=======
private:
	double newY;

public:
	void SetMainHarnessY(double fNewY);
	double GetMainHarnessY();

};

typedef std::shared_ptr<CWireHarnessSegment> WireHarnessSegmentPointer;
typedef std::vector <std::shared_ptr<CWireHarnessSegment>> WireHarnessSegmentPointerList;
