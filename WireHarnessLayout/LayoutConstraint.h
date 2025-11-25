#pragma once
#include <vector>
#include <memory>
#include "globalfunctions.h"
#include "Vector2D.h"
#include "WireHarnessSegment.h"
#include <cmath>
#include <fstream>
#include<algorithm>
#include<json/json.h>

class LayoutConstraint
{
public:
	static double m_MaxDeltaTheta;  //每次线束转动的最大角度（绝对值）；
	static double m_MaxDeltaXY;     //每次线束端点移动的最大距离（x,y方向的约束相同）
	static void  CalibrateMoveVector2D(std::shared_ptr<CWireHarnessSegment>& pCurSegment, Vector2D& moveVector2D);
public:
	LayoutConstraint();
public:
	void   SetWeight(double fWeight);
	double GetWeight();
	Vector2D GetMoveVector2D();

public: //纯虚函数，子类必须重载；2022-12-08，罗月童；
	virtual bool InitConfiguration(Json::Value root) = 0;
	virtual bool CalculateMoveVector2D(int  nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList) = 0;
	virtual bool SetConfiguration(const WireHarnessSegmentPointer& Segment) = 0;
	virtual bool SetConfigurationForSpecialSegment(int nIndex, int nJndex, WireHarnessSegmentPointerList& SegmentList) = 0;
protected:
	double    m_fWeight;
	Vector2D  m_MoveVector2D;   //根据该约束的移动向量；
};

typedef std::vector<std::shared_ptr<LayoutConstraint>> LayoutConstraintPointerList;    //类型重定义，使得代码更简洁；
typedef std::shared_ptr<LayoutConstraint> LayoutConstraintPointer;


