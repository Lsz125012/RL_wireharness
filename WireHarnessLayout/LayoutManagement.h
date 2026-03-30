#pragma once
#include <vector>
#include <memory>
#include "WireHarnessSegment.h"
#include "Vector2D.h"
#include "LayoutConstraint.h"
#include "globalfunctions.h"
#include "LayoutConstraint_Rectangle.h"


#include "SocketServer.h"
#include "RLClient.h"
using namespace std;


class CLayoutManagement
{
public:
	CLayoutManagement();
	~CLayoutManagement();
public:
	void SetSegmentTree(std::shared_ptr<CWireHarnessSegment> pRootSegment);
	std::shared_ptr<CWireHarnessSegment> GetRootSegment();
	std::shared_ptr<CWireHarnessSegment> GetSegment(int nIndex);
	int  GetSegmentCount();

private:
	void AddTreeToSegmentList(std::shared_ptr<CWireHarnessSegment> pRootNode);

private:
	WireHarnessSegmentPointer     m_pRootSegment;  //根线束段；
	WireHarnessSegmentPointerList m_SegmentList;   //所有线束段的列表（冗余数据，便于操作）；

//*********************下述内容和布局相关（SGD Based Layout）*******************************//
public:
	bool PerformSGD();
	bool MarkAccordingToBreakingConstraint();
	bool InsertRectangleBoxAll();

private://标注框处理相关
	bool InsertOneRectangleBox(WireHarnessSegmentPointer &I_Segment, RectangleBox *CurRectangle);
	bool InsertOneEdgeRectangleBox(WireHarnessSegmentPointer &I_Segment,RectangleBox *CurRectangle);
	bool InsertOnePointRectangleBox(WireHarnessSegmentPointer &I_Segment, RectangleBox *CurRectangle);

private:
	double CalculateStepSize(int iter);
	double CalculateAlpha(int iter);
	bool RandomList(int nCount, std::vector<pair<int, int>>& moveLineList);
	bool PerformSGD_OneIteration(double fCurStepSize, double alpha, int iter);
	bool CalculateMovementVector(int nIndex, int nJndex, Vector2D& MovementVector2D);
	bool TwiceCalibrateMoveVector2D(int nIndex ,Vector2D &movementVector2D);
	bool BoundingBoxJudge(int nIndex, int nJndex);
	bool MoveWireHarnessSegement(int nIndex, Vector2D MovementVector2D, double alpha);
	bool ShowResultAfterOneIteration(int iter);
	bool InitConstraintListParameter();
	bool InitSegmentListConstrainParameter();
	bool GenerateParameter();
	bool SGDBreak(int iter);
	bool SpecialAdjustConstraintForTwoSegment(WireHarnessSegmentPointer &I_Segment, WireHarnessSegmentPointer &J_Segment);
	bool AdjustConstraintListParameter();
	RectangleBox* IfThisSegmentHaveEdgeIdentifyings(WireHarnessSegmentPointer pSegment);
	WireHarnessSegmentPointer GetToubleBrotherSegment(WireHarnessSegmentPointer I_Segment);
	WireHarnessSegmentPointer GetToubleChildSegment(const WireHarnessSegmentPointer &I_Segment);

private://处理次级主干
	bool SetAllDepth(WireHarnessSegmentPointer pRoot, int Depth);
	bool FindDepthestSegmentThisBranch(WireHarnessSegmentPointer pSecondRoot, WireHarnessSegmentPointer& pDepthestSegment);
	bool SetWeight4SpacialSegment(int iter);
	bool HandleSecondaryHarnessSegment();

private://平移策略
	bool MoveWholeSegmentLayoutUpOrDown();
	int  m_nIfMoveUpOrDown;//0代表不能动，1代表可以上下平移

public:
	LayoutConstraintPointerList m_layoutConstraintList;   //一系列约束；

private://标记是否满足约束要求
	bool   InitMark();
	bool   MarkAccordingToCross();
	bool   MarkAccordingToAngle();
	bool   MarkAccordingToDistance();
	double CaculatePoint2LineDistance(WireHarnessSegmentPointer I_Segment, WireHarnessSegmentPointer J_Segment);


private://SGD迭代相关参数；
	int    m_nMaxIterationSGD;
	int    m_nMaxBackTime;
	double m_fMaxStepSize;
	double m_fMinStepSize;
	double m_fRectangleGap;

private://标注框排布相关参数
	double m_fEdgeVerticalSize;  //向上的最大移动范围(也是向下的），沿线束垂线方向
	double m_fPointVerticalSize; //向上的最大移动范围(也是向下的），沿线束垂线方向
	double m_fPointParallelSize; // 向右的最大移动范围(也是向左的），沿线束方向
	double m_fRectangleMoveStep;

	//=============能量模型相关参数和函数==================；
private:
	std::vector<Vector2D> m_MoveVectorListThisIteration;    //当前轮次各线束段的调整量，数组大小：nCount*nCount
	std::vector<double>   m_EnergyListEveryIteration;       //每一轮中的平均调整量列表
	std::vector<double>   m_MaxAdjustListEveryIteration;    //每一轮中的最大调整量列表
private:
	bool CalculateEnergy(double fStepSize);

	//=============socket初始布局接收信息相关参数==================；
private:
	//刘世钊添加消息接收器
	std::unique_ptr<LayoutSocketServer> m_socketServer;
	RLClient* rlClient = nullptr;

	//=============socket初始布局接收信息相关函数==================；
public:
	//消息接收代码
	bool StartSocketServer(int port = 8888);
	bool StartSocketServerWithRL(int port);
	void StopSocketServerWithRL();
	void StopSocketServer();
	void HandleReceivedLayoutData(const Json::Value& layoutData);

	bool RandomSegment(int nCount, std::vector<int>& segmentList);

private:
	int CrossNum = 0;
	int AngleNum = 0;
	int DistanceNum = 0;
	int BoardlineNum = 0;
	double CrossDegree = 0;
	double AngleDegree = 0;
	double DistanceDegree = 0;
	double BoardlineDegree = 0;

public:
	bool SetCrossNum(int CrossNum);
	bool SetAngleNum(int AngelNum);
	bool SetDistanceNum(int DistanceNum);
	bool SetBoardlineNum(int BoardlineNum);

	bool SetCrossDegree(double CrossDegree);
	bool SetAngleDegree(double AngleDegree);
	bool SetDistanceDegree(double DistanceDegree);
	bool SetBoardlineDegree(double BoardlineDegree);

	int GetCrossNum();
	int GetAngleNum();
	int GetDistanceNum();
	int GetBoardlineNum();

	double GetCrossDegree();
	double GetAngleDegree();
	double GetDistanceDegree();
	double GetBoardlineDegree();

	int PreAllCount = 0;
	double PreAllDegree = 0.0;

	bool PerformSGD_OneIteration_RL(double fCurStepSize, double alpha, int iter, Json::Value weights);
	void HandleReceivedLayoutDataWithRL(const Json::Value& layoutData);
	bool PerformSGD_OneIteration_With_RL(double fCurStepSize, double alpha, int iter, Json::Value weights);
	bool PerformSGDRL();
	bool PerformSGD_With_RL();
	void SocketTestRL(const Json::Value& layoutData);
	void SocketWithRL();
	//约束计数
	bool MarkAccordingToCrossNum();
	bool MarkAccordingToCrossDegree();
	bool MarkAccordingToAngleNum();
	bool MarkAccordingToAngleDegree();
	bool MarkAccordingToDistanceNum();

	bool MarkAccordingToDistanceDegree();

	bool MarkAccordingToBoardlineNum();

	bool MarkAccordingToBoardlineDegree();

	bool MarkAccordingToBreakingConstraintNum();

	bool MarkAccordingToBreakingConstraintDegree();

	//获取状态
	Json::Value CollectStateInfo(int idxA, int idxB);

	Json::Value CollectStateInfo();

	Json::Value CollectStateInfo(int idxA);

	void UpdateConstraintWeights(const Json::Value& weights, int nIndex);

	double CalculateReward();

private:
	/*************************
	* author:刘世钊
	* 作用：记录边列表信息，用于传入GCN当拓扑
	*/
	//存储边列表信息
	std::vector<std::pair<int, int>> m_edges;   // 全局边列表
	std::vector<std::shared_ptr<CWireHarnessSegment>> m_pSegments;
};