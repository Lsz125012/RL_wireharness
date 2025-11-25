#include "test.h"
#include"../Node.h"

//=================================================================
//Function:输出一轮各线束调整结果(各线束段的长度，角度，起点终点坐标)
//Author:罗月童
//CreateTime:2022-11-5
//==================================================================
bool ShowHarnessSegmentTree(WireHarnessSegmentPointer pSegments[], int nSize)
{
	std::shared_ptr<CWireHarnessSegment> p;
	for (int i = 0; i < nSize; i++)
	{
		p = pSegments[i];
		double fLength = p->GetLength();
		double fAngle = p->GetAngle()* 180 / PI; //转换为度；
		double fStartPoint[2], fEndPoint[2];
		p->GetStartPoint(fStartPoint);
		p->GetEndPoint(fEndPoint);
		printf("%03d:fLength= %5.3f, fAngle= %5.3f, \tStart:(%5.3f,%5.3f),     \tEnd:(%5.3f,%5.3f)\n",
			i,
			fLength,
			fAngle,
			fStartPoint[0], fStartPoint[1],
			fEndPoint[0], fEndPoint[1]);
	}
	return true;
}

//============================================
//Function:EasyX显示一轮各线束调整结果的界面
//Author:罗睿明
//CreateTime:2022-11-15
//============================================
bool EasyXLinePaint(WireHarnessSegmentPointer pSegments[], int nSize)
{
	setbkcolor(RGB(237, 236, 236));
	cleardevice();//清空界面
	////画坐标轴

	setlinecolor(BLACK);
	//line(-900, 0, 900, 0);
	//line(0, -300, 0, 300);
	line(-9000, 700, 9000, 700);
	line(-9000, -700, 9000, -700);
	double start[2];
	double end[2];
	std::shared_ptr<CWireHarnessSegment> p;
	for (int i = 0; i < nSize; i++)
	{
		p = pSegments[i];
		p->GetStartPoint(start);
		p->GetEndPoint(end);
		setlinecolor(GREEN);
		if (p->m_status_angle == false || p->m_status_cross == false || p->m_status_distance == false)
		{
			setlinecolor(RED);
		}
		else
		{
			setlinecolor(GREEN);
		}
		//if (p->m_bfrozen == true)
		//{
		//	setlinecolor(BLUE);
		//}
		settextcolor(BLACK);
		//TCHAR s[6];
		//_stprintf_s(s, _T("%d"), i);		// 高版本 VC 推荐使用 _stprintf_s 函数
		//outtextxy((start[0] + end[0]) / 2, (start[1] + end[1]) / 2, s);
		line(start[0], start[1], end[0], end[1]);

		//double AngleTox = pSegments[i]->GetAngleToXAxis();
		/*Point2D startP;
		startP.m_x = start[0];
		startP.m_y = start[1];
		for (int j = 0; j < p->GetRectangleNum(); j++)
		{
			RectangleBox* myRectangle = p->GetRectangleBox(j);
			if (myRectangle->m_nAdjustType == 0)
			{
				setlinecolor(RGB(239, 52, 115));
				vector<Point2D> myPoint = myRectangle->GetRectangleBoxPoints();
				line(myPoint[0].m_x, myPoint[0].m_y, myPoint[1].m_x, myPoint[1].m_y);
				line(myPoint[1].m_x, myPoint[1].m_y, myPoint[2].m_x, myPoint[2].m_y);
				line(myPoint[2].m_x, myPoint[2].m_y, myPoint[3].m_x, myPoint[3].m_y);
				line(myPoint[3].m_x, myPoint[3].m_y, myPoint[0].m_x, myPoint[0].m_y);
			}
			else if(myRectangle->m_nAdjustType == 1)
			{
				setlinecolor(RGB(255,128,0));
				myRectangle->UpDateExtraData(startP, AngleTox);
				vector<Point2D> myPoint = myRectangle->GetRectangleBoxPoints();
				line(myPoint[0].m_x, myPoint[0].m_y, myPoint[1].m_x, myPoint[1].m_y);
				line(myPoint[1].m_x, myPoint[1].m_y, myPoint[2].m_x, myPoint[2].m_y);
				line(myPoint[2].m_x, myPoint[2].m_y, myPoint[3].m_x, myPoint[3].m_y);
				line(myPoint[3].m_x, myPoint[3].m_y, myPoint[0].m_x, myPoint[0].m_y);
			}
			else
			{
				setlinecolor(RGB(128,0,128));
				myRectangle->UpDateExtraData(startP, AngleTox);
				vector<Point2D> myPoint = myRectangle->GetRectangleBoxPoints();
				line(myPoint[0].m_x, myPoint[0].m_y, myPoint[1].m_x, myPoint[1].m_y);
				line(myPoint[1].m_x, myPoint[1].m_y, myPoint[2].m_x, myPoint[2].m_y);
				line(myPoint[2].m_x, myPoint[2].m_y, myPoint[3].m_x, myPoint[3].m_y);
				line(myPoint[3].m_x, myPoint[3].m_y, myPoint[0].m_x, myPoint[0].m_y);
			}
		}*/
	}
	return true;
}

//==========================================================================================
// Function:基于两点确定一条线段数学原理，由NodeList点列表创建pSegmentsList列表（类型转换算法）
// Author:罗睿明
// CreateTime:2022-12-24
//==========================================================================================
bool ExtractInfoFromNodesToWireHarnessSegments(vector<CNode*> nodes, WireHarnessSegmentPointerList& pSegments, vector<EdgeIdentifying> EdgeRectangles, vector<PointIdentifying> PointRectangles)
{
	CNode* pRoot = FindRoot(nodes);
	vector<double> fAngleToAxisList;
	CreateHarnessList(pRoot, nodes, pSegments, fAngleToAxisList);
	if (!CreateKinship(pSegments))
	{
		return false;
	}
	if (!HandlingEdgeIdentifyings(pSegments, EdgeRectangles))
	{
		return false;
	}
	if (!HandlingPointIdentifyings(pSegments, PointRectangles))
	{
		return false;
	}
	if (!HandlingMultiNegativePlate(pSegments))
	{
		return false;
	}
	return true;
}

//============================================
// Function:单独处理多负线板绑定情况
// Author:罗睿明
// CreateTime:2023-4-11
//============================================
bool HandlingMultiNegativePlate(WireHarnessSegmentPointerList& pSegments)
{
	for (int i = 0; i < pSegments.size(); i++)
	{
		if (pSegments[i]->m_nNegativePlateNum == -1 && pSegments[i]->GetChildrenCount() > 0)
		{
			if (pSegments[i]->GetChildrenCount() != 3 && pSegments[i]->GetChild(0)->m_nNegativePlateNum == -2)
			{
				for (int j = 0; j < pSegments[i]->GetChildrenCount(); j++)
				{
					pSegments[i]->GetChild(j)->m_nNegativePlateNum = -1;
				}
			}
		}
	}
	return true;
}

//============================================
// Function:单独获取边矩形框信息
// Author:罗睿明,陈绩
// CreateTime:2023-6-27
//============================================
bool HandlingEdgeIdentifyings(WireHarnessSegmentPointerList& pSegments, vector<EdgeIdentifying> EdgeRectangles)
{
	for (int i = 0; i < EdgeRectangles.size(); i++)
	{
		for (int j = 0; j < pSegments.size(); j++)
		{
			//如果线束起点终点能在EdgeRectangle列表中找到对应，就给本线束构造这个边矩形框
			if (pSegments[j]->GetStartNodeNum() == EdgeRectangles[i].EdgeNodes[0] && pSegments[j]->GetEndNodeNum() == EdgeRectangles[i].EdgeNodes[1]
			||  pSegments[j]->GetStartNodeNum() == EdgeRectangles[i].EdgeNodes[1] && pSegments[j]->GetEndNodeNum() == EdgeRectangles[i].EdgeNodes[0])
			{
				RectangleBox* rectangle = new RectangleBox();//边矩形框
				//初始化线束的起点、终点、绝对坐标
				Point2D startP, endP,absoluteP, oppositeP;
				double point[2];//临时存储坐标的变量
				pSegments[j]->GetStartPoint(point);
				startP.m_x = point[0];
				startP.m_y = point[1];
				pSegments[j]->GetEndPoint(point);
				endP.m_x = point[0];
			    endP.m_y = point[1];
				absoluteP.m_x = EdgeRectangles[i].AbsolutePosition.m_x;
				absoluteP.m_y = EdgeRectangles[i].AbsolutePosition.m_y;
				//绝对坐标转换成相对坐标
				oppositeP = rectangle->GetOppositePoint2D(startP, endP, absoluteP);
				rectangle->SetCoordinateToWireHarnessSegment(oppositeP);
				rectangle->m_Attribute = true;
				rectangle->m_nAdjustType = EdgeRectangles[i].AdjustType;
				rectangle->m_nDirection = EdgeRectangles[i].Direction;
				rectangle->m_nNode1 = pSegments[j]->GetStartNodeNum();
				rectangle->m_nNode2 = pSegments[j]->GetEndNodeNum();
				rectangle->SetRectangleBoxLengthX(EdgeRectangles[i].X);
				rectangle->SetRectangleBoxLengthY(EdgeRectangles[i].Y);
				rectangle->UpDateExtraData(startP, pSegments[j]->GetAngleToXAxis());
				pSegments[j]->AddRectangleBox(rectangle);
				break;
			}
		}
	}
	return true;
}
//============================================
// Function:单独获取点矩形框信息
// Author:陈绩
// CreateTime:2023-6-27
//============================================
bool HandlingPointIdentifyings(WireHarnessSegmentPointerList& pSegments, vector<PointIdentifying> PointRectangles)
{
	for (int i = 0; i < PointRectangles.size(); i++)
	{
		for (int j = 0; j < pSegments.size(); j++)
		{
			//如果线束起点终点能在EdgeRectangle列表中找到对应，就给本线束构造这个边矩形框
			if (pSegments[j]->GetStartNodeNum() == PointRectangles[i].Node||
				pSegments[j]->GetEndNodeNum() == PointRectangles[i].Node)
			{
				RectangleBox* rectangle = new RectangleBox();//点矩形框
				//初始化线束的起点、终点、绝对坐标
				Point2D startP, endP, absoluteP, oppositeP;
				double point[2];//临时存储坐标的变量
				pSegments[j]->GetStartPoint(point);
				startP.m_x = point[0];
				startP.m_y = point[1];
				pSegments[j]->GetEndPoint(point);
				endP.m_x = point[0];
				endP.m_y = point[1];
				absoluteP.m_x = PointRectangles[i].AbsolutePosition.m_x;
				absoluteP.m_y = PointRectangles[i].AbsolutePosition.m_y;
				//绝对坐标转换成相对坐标
				oppositeP = rectangle->GetOppositePoint2D(startP, endP, absoluteP);
				rectangle->SetCoordinateToWireHarnessSegment(oppositeP);
				rectangle->m_Attribute = false;
				rectangle->m_nDirection = PointRectangles[i].Direction;
				rectangle->m_nAdjustType = PointRectangles[i].AdjustType;
				rectangle->m_nNode1 = PointRectangles[i].Node;
				rectangle->SetRectangleBoxLengthX(PointRectangles[i].X);
				rectangle->SetRectangleBoxLengthY(PointRectangles[i].Y);
				rectangle->UpDateExtraData(startP, pSegments[j]->GetAngleToXAxis());
				pSegments[j]->AddRectangleBox(rectangle);
				break;
			}
		}
	}
	return true;
}

CNode* FindRoot(vector<CNode*> nodes)
{
	int nXMinIndex = -1;     //y=0中横坐标最小点的下标
	double fXMin = 99999.0;  //最小横坐标
	for (int i = 0; i < nodes.size(); i++)
	{
		//思路：寻找主干上x最小的点作为根节点
		if (nodes[i]->GetType() == 1)
		{
			if (nodes[i]->GetCoord().m_x < fXMin)
			{
				nXMinIndex = i;
				fXMin = nodes[i]->GetCoord().m_x;
			}
		}

	}
	return nodes[nXMinIndex];
}

//==============================================================================
// Function:初始化线束段列表，保存其半径，长度，角度，起点终点编号，标识位
// Author:罗睿明
// CreateTime:2022-12-24
//==============================================================================
void CreateHarnessList(CNode* p, vector<CNode*> nodes, WireHarnessSegmentPointerList& pSegments, vector<double>& fAngleToAxisList)
{
	if (NULL == p || nodes.size() <= 1)  //只要保证nodes至少有两个点后续代码就可以顺利进行
	{
		return;
	}
	for (int i = 0; i < p->GetEdgeNum(); i++)
	{
		int n = p->GetEdge(i)->m_iEndnum;
		CNode* pchild = new CNode;
		pchild = nodes[n]; //前提：json文件中点的编号按自然数从小到大顺序排列的
		if (JudegWhichElder(p, pchild, pSegments))//如果没有这个if判断，最后的程序会陷入死循环，线束列表pSegments中不断创建新的元素
		{
			std::shared_ptr<CWireHarnessSegment> CurSegment(new CWireHarnessSegment);
			CNode* rootNode = FindRoot(nodes);
			CurSegment->SetMainHarnessY(rootNode->GetCoord().m_y);//每次创建新的线束段时，需要根据新的起点位置（默认为0，0）平移整个布局结果
		//【①半径】
			double CurRadius = p->GetEdge(i)->m_fDiameter / 2;
			CurSegment->SetRadius(CurRadius);
		//【②长度】
			double CurLength = p->GetEdge(i)->m_fLength;
			CurSegment->SetLength(CurLength);
		//【③起点】
			int CurStartNodeNum = p->GetNum();
			CurSegment->SetStartNodeNum(CurStartNodeNum);
		//【④终点】
			int CurEndNodeNum = p->GetEdge(i)->m_iEndnum;
			CurSegment->SetEndNodeNum(CurEndNodeNum);
		//【⑤角度】
			double ParentAngleToAxis = 0.0;
			double CurAngleToAxis = atan2(pchild->GetCoord().m_y - p->GetCoord().m_y, pchild->GetCoord().m_x - p->GetCoord().m_x);
			fAngleToAxisList.push_back(CurAngleToAxis);            //角度存入全局列表中作为中间量
			if (p == FindRoot(nodes))//(1)根结点的Angle等于CurAngleToAxis
			{
				CurSegment->SetAngle(CurAngleToAxis);
			}
			else                     //(2)非根结点的Angle等于CurSegment线束关于x轴角度 - CurSegment的父线束关于x轴角度
			{
				for (int j = 0; j < pSegments.size(); j++)//设计for循环来寻找CurSegment的父线束
				{
					if (pSegments[j]->GetEndNodeNum() == CurSegment->GetStartNodeNum())
					{
						ParentAngleToAxis = fAngleToAxisList[j];//fAngleToAxisList和WireHarnessSegmentPointerList中信息是一一对应的
					}
				}
				double RelativeAngle = CurAngleToAxis - ParentAngleToAxis;
				//对RelativeAngle进行修正
				if (RelativeAngle > PI)
				{
					RelativeAngle = RelativeAngle - 2 * PI;
				}
				if (RelativeAngle < -PI)
				{
					RelativeAngle = RelativeAngle + 2 * PI;
				}
				CurSegment->SetAngle(RelativeAngle);
			}
		//【⑥标识位】：主干/负线板
			//(1)主干判断：如果该线束段起点终点type都是1，说明为主干线束段
			if (p->GetType() == 1 && pchild->GetType() == 1)
			{
				CurSegment->m_bfrozen = true;
			}
			//(2)负线板判断：如果该线束起点终点type是2或3，说明为负线板线束段
			if (p->GetType() >= 2 && pchild->GetType() >= 2)
			{
				CurSegment->m_nNegativePlateNum = -2;//后续按照 -2 来识别负线板线束，分组成序号：0，1，2...（默认值-1为常规线束）
			}

			pSegments.push_back(CurSegment);
			CreateHarnessList(pchild, nodes, pSegments, fAngleToAxisList);
		}
	}
}

//=======================================================================================================
// Function:按某种规则判断长幼关系，如果不满足就中止递归
// Purpose:json文件中节点信息的边列表中有重复信息，边信息的另外一个点除了包含子节点，还包含了父CNode结点！
// Author:罗睿明
// CreateTime:2022-12-24
//=======================================================================================================
bool JudegWhichElder(CNode* p, CNode* q, WireHarnessSegmentPointerList pSegments)
{
	if (pSegments.size() == 0)
	{
		return true;
	}
	else
	{
		for (int i = 0; i < pSegments.size(); i++)
		{	//pSegments[i]起点和终点恰好与p,q相反
			if (pSegments[i]->GetStartNodeNum() == q->GetNum() && pSegments[i]->GetEndNodeNum() == p->GetNum())
			{
				return false;
			}
		}
		return true;
	}
}

//============================================================
// Function:按保存的起点终点编号，递归链接各线束间的父子关系
// Author:罗睿明
// CreateTime:2022-12-24
//============================================================
bool CreateKinship(WireHarnessSegmentPointerList& pSegments)
{
	if (pSegments.size() == 0)
	{
		return false;
	}
	pSegments[0]->SetParent(NULL);
	for (int i = 0; i < pSegments.size(); i++)
	{
		for (int j = 0; j < pSegments.size(); j++)
		{
			if (pSegments[i]->GetEndNodeNum() == pSegments[j]->GetStartNodeNum())
			{
				pSegments[j]->SetParent(pSegments[i]);
				pSegments[i]->AddChild(pSegments[j]);
			}
		}
	}
	return true;
}

double GetDistance(Point2D point1, Point2D point2, Point2D point3)
{
	double x1 = point1.m_x;
	double y1 = point1.m_y;
	double x2 = point2.m_x;
	double y2 = point2.m_y;
	double x0 = point3.m_x;
	double y0 = point3.m_y;
	double distance;
	distance = fabs(((y1 - y2) * x0 - (x1 - x2) * y0 + (x1 * y2 - x2 * y1)) / sqrt(pow(y1 - y2, 2) + pow(x1 - x2, 2)));    //点到直线公式

	return distance;
}

///**
// * @brief 实现四川公司的Qt线束点的json文件到我们设计的数据结构vector<CNode*>
// * @param graphData 输出vector<CNode*>
// * @return
// */
vector<CNode*> LoadJsonToNodes(char* strFileName,vector<EdgeIdentifying>& EdgeRectangles,vector<PointIdentifying>& PointRectangles)
{
	//解析Json到vector<Node*>
	Json::Reader reader;
	Json::Value root;
	std::ifstream is;
	vector<CNode*> CNodeList;
	is.open(strFileName, std::ios::binary);
	if (reader.parse(is, root))
	{
		int index0 = 0, index1 = 1, index2 = 2;//单纯用于解析无意义
		Json::Value Nodes = root["Points"];
		Json::Value PointBox = root["PointIdentifyings"];
		Json::Value EdgeBox = root["EdgeIdentifyings"];
		int PointBox_size = PointBox.size();
		int EdgeBox_size = EdgeBox.size();
		int Node_size = Nodes.size();
		EdgeRectangles.clear();
		for (int k = 0; k < EdgeBox_size; k++)
		{
			EdgeIdentifying EdgeRectangle;
			EdgeRectangle.EdgeNodes.push_back(EdgeBox[k]["EdgeNodes"][index1].asInt());
			EdgeRectangle.EdgeNodes.push_back(EdgeBox[k]["EdgeNodes"][index0].asInt());
			EdgeRectangle.X = EdgeBox[k]["Size"][index0].asDouble();
			EdgeRectangle.Y = EdgeBox[k]["Size"][index1].asDouble();
			EdgeRectangle.AbsolutePosition.m_x = EdgeBox[k]["Position"][index0].asDouble();
			EdgeRectangle.AbsolutePosition.m_y = EdgeBox[k]["Position"][index1].asDouble();
			EdgeRectangle.AdjustType = EdgeBox[k]["AdjustType"].asInt();
			EdgeRectangle.Direction =  EdgeBox[k]["Direction"].asInt();
			EdgeRectangles.push_back(EdgeRectangle);
		}
		for (int k = 0; k < PointBox_size; k++)
		{
			PointIdentifying PointRectangle;
			PointRectangle.X = PointBox[k]["Size"][index0].asDouble();
			PointRectangle.Y = PointBox[k]["Size"][index1].asDouble();
			PointRectangle.AbsolutePosition.m_x = PointBox[k]["Position"][index0].asDouble();
			PointRectangle.AbsolutePosition.m_y = PointBox[k]["Position"][index1].asDouble();
			PointRectangle.Node = PointBox[k]["Node"].asInt();
			PointRectangle.Direction = PointBox[k]["Direction"].asInt();
			PointRectangle.AdjustType = PointBox[k]["AdjustType"].asInt();
			PointRectangles.push_back(PointRectangle);
		}
		for (int i = 0; i < Node_size; i++)
		{
			CNode* CNode_Now = new CNode();
			Json::Value node = root["Points"][i];
			Json::Value Coord = root["Points"][i]["Coord"];
			//解析坐标
			Point2D CoordP;
			CoordP.m_x = Coord[index0].asDouble();
			CoordP.m_y = Coord[index1].asDouble();
			CNode_Now->SetCoord(CoordP);

			Json::Value Edge = node["Edge"];
			for (int j = 0; j < Edge.size(); j++)
			{
				CEdgeList* CEdgeList_Now = new CEdgeList();
				CEdgeList_Now->m_iEndnum = Edge[j][index0].asInt();
				CEdgeList_Now->m_fDiameter = Edge[j][index1].asDouble();
				CEdgeList_Now->m_fLength = Edge[j][index2].asDouble();
				CNode_Now->AddEdge(CEdgeList_Now);
			}
			Json::Value Node = root["Points"][i]["Node"];
			Json::Value Type = root["Points"][i]["Type"];
			CNode_Now->SetType(Type.asInt());
			CNode_Now->SetNum(Node.asInt());
			CNodeList.push_back(CNode_Now);
		}
	}
	is.close();
	return CNodeList;
}
//===============================================================================
// Function：从python代码接收初始化布局信息,直接得到数据而不读取文件
// Author：刘世钊
// Create Date: 2025-11-11
//===============================================================================
vector<CNode*> LoadJsonDataToNodes(const Json::Value& layoutData,vector<EdgeIdentifying>& EdgeRectangles,vector<PointIdentifying>& PointRectangles)
{
	vector<CNode*> CNodeList;

	if (layoutData.isNull() || !layoutData.isObject()) {
		std::cerr << "Invalid JSON layoutData!" << std::endl;
		return CNodeList;
	}

	int index0 = 0, index1 = 1, index2 = 2;

	// 直接从 layoutData 中取字段
	const Json::Value& Nodes = layoutData["Points"];
	const Json::Value& PointBox = layoutData["PointIdentifyings"];
	const Json::Value& EdgeBox = layoutData["EdgeIdentifyings"];

	int PointBox_size = PointBox.size();
	int EdgeBox_size = EdgeBox.size();
	int Node_size = Nodes.size();

	// 清空旧的标注数据
	EdgeRectangles.clear();
	PointRectangles.clear();

	// --- 解析 EdgeIdentifyings ---
	for (int k = 0; k < EdgeBox_size; k++)
	{
		EdgeIdentifying EdgeRectangle;
		EdgeRectangle.EdgeNodes.push_back(EdgeBox[k]["EdgeNodes"][index1].asInt());
		EdgeRectangle.EdgeNodes.push_back(EdgeBox[k]["EdgeNodes"][index0].asInt());
		EdgeRectangle.X = EdgeBox[k]["Size"][index0].asDouble();
		EdgeRectangle.Y = EdgeBox[k]["Size"][index1].asDouble();
		EdgeRectangle.AbsolutePosition.m_x = EdgeBox[k]["Position"][index0].asDouble();
		EdgeRectangle.AbsolutePosition.m_y = EdgeBox[k]["Position"][index1].asDouble();
		EdgeRectangle.AdjustType = EdgeBox[k]["AdjustType"].asInt();
		EdgeRectangle.Direction = EdgeBox[k]["Direction"].asInt();
		EdgeRectangles.push_back(EdgeRectangle);
	}

	// --- 解析 PointIdentifyings ---
	for (int k = 0; k < PointBox_size; k++)
	{
		PointIdentifying PointRectangle;
		PointRectangle.X = PointBox[k]["Size"][index0].asDouble();
		PointRectangle.Y = PointBox[k]["Size"][index1].asDouble();
		PointRectangle.AbsolutePosition.m_x = PointBox[k]["Position"][index0].asDouble();
		PointRectangle.AbsolutePosition.m_y = PointBox[k]["Position"][index1].asDouble();
		PointRectangle.Node = PointBox[k]["Node"].asInt();
		PointRectangle.Direction = PointBox[k]["Direction"].asInt();
		PointRectangle.AdjustType = PointBox[k]["AdjustType"].asInt();
		PointRectangles.push_back(PointRectangle);
	}

	// --- 解析 Points ---
	for (int i = 0; i < Node_size; i++)
	{
		const Json::Value& node = Nodes[i];
		CNode* CNode_Now = new CNode();

		// 坐标
		const Json::Value& Coord = node["Coord"];
		Point2D CoordP;
		CoordP.m_x = Coord[index0].asDouble();
		CoordP.m_y = Coord[index1].asDouble();
		CNode_Now->SetCoord(CoordP);

		// 边
		const Json::Value& Edge = node["Edge"];
		for (int j = 0; j < Edge.size(); j++)
		{
			CEdgeList* CEdgeList_Now = new CEdgeList();
			CEdgeList_Now->m_iEndnum = Edge[j][index0].asInt();
			CEdgeList_Now->m_fDiameter = Edge[j][index1].asDouble();
			CEdgeList_Now->m_fLength = Edge[j][index2].asDouble();
			CNode_Now->AddEdge(CEdgeList_Now);
		}

		// 类型和编号
		CNode_Now->SetType(node["Type"].asInt());
		CNode_Now->SetNum(node["Node"].asInt());

		CNodeList.push_back(CNode_Now);
	}

	return CNodeList;
}


/**
 * @brief 实现我们设计的数据结构vector<CNode*>直接到四川项目数据json格式
 * @param graphData 输出Graph.json文件
 * @return
 */
bool SaveNodesToJson(char* strFileName, vector<CNode*> nodes, WireHarnessSegmentPointerList pSegments)
{
	Json::Value root;
	Json::Value Nodes;
	Json::FastWriter writer;
	std::ofstream os;
	os.open(strFileName, std::ios::binary);
	int index0 = 0, index1 = 1, index2 = 2;//用于解析文件的下标
	for (int i = 0; i < nodes.size(); i++)
	{
		CNode* CurNode = nodes[i];
		Point2D CurPoint = CurNode->GetCoord();
		Nodes[i]["Coord"][index0] = CurPoint.m_x;
		Nodes[i]["Coord"][index1] = CurPoint.m_y;
		for (int j = 0; j < CurNode->GetEdgeNum(); j++)
		{
			CEdgeList* CurEdge = CurNode->GetEdge(j);
			Nodes[i]["Edge"][j][index0] = CurEdge->m_iEndnum;
			Nodes[i]["Edge"][j][index1] = CurEdge->m_fDiameter;
			Nodes[i]["Edge"][j][index2] = CurEdge->m_fLength;
		}
		Nodes[i]["Node"] = CurNode->GetNum();
		Nodes[i]["Type"] = CurNode->GetType();
	}
	root["Points"] = Nodes;
	int PointIdentifyingsIndex = 0;
	int EdgeIdentifyingsIndex = 0;//点个边标识下标
	for (int i = 0; i < pSegments.size(); i++)
	{
		for (int j = 0; j < pSegments[i]->GetRectangleNum(); j++)
		{
			RectangleBox* Currectangle = pSegments[i]->GetRectangleBox(j);
			if (Currectangle->m_Attribute == true)
			{
				Point2D CenterPoint = Currectangle->GetCenterPoint();
				root["EdgeIdentifyings"][EdgeIdentifyingsIndex]["EdgeNodes"][index0] = Currectangle->m_nNode1;
				root["EdgeIdentifyings"][EdgeIdentifyingsIndex]["EdgeNodes"][index1] = Currectangle->m_nNode2;
				root["EdgeIdentifyings"][EdgeIdentifyingsIndex]["Position"][index0] = CenterPoint.m_x;
				root["EdgeIdentifyings"][EdgeIdentifyingsIndex]["Position"][index1] = CenterPoint.m_y;
				root["EdgeIdentifyings"][EdgeIdentifyingsIndex]["Size"][index0] = Currectangle->GetRectangleBoxLengthX();
				root["EdgeIdentifyings"][EdgeIdentifyingsIndex]["Size"][index1] = Currectangle->GetRectangleBoxLengthY();
				root["EdgeIdentifyings"][EdgeIdentifyingsIndex]["AdjustType"] = Currectangle->m_nAdjustType;
				root["EdgeIdentifyings"][EdgeIdentifyingsIndex]["Direction"] = Currectangle->m_nDirection;
				EdgeIdentifyingsIndex++;
			}
			else
			{
				Point2D CenterPoint = Currectangle->GetCenterPoint();
				root["PointIdentifyings"][PointIdentifyingsIndex]["Node"] = Currectangle->m_nNode1;
				root["PointIdentifyings"][PointIdentifyingsIndex]["Position"][index0] = CenterPoint.m_x;
				root["PointIdentifyings"][PointIdentifyingsIndex]["Position"][index1] = CenterPoint.m_y;
				root["PointIdentifyings"][PointIdentifyingsIndex]["Size"][index0] = Currectangle->GetRectangleBoxLengthX();
				root["PointIdentifyings"][PointIdentifyingsIndex]["Size"][index1] = Currectangle->GetRectangleBoxLengthY();
				root["PointIdentifyings"][PointIdentifyingsIndex]["AdjustType"] = Currectangle->m_nAdjustType;
				root["PointIdentifyings"][PointIdentifyingsIndex]["Direction"] = Currectangle->m_nDirection;
				PointIdentifyingsIndex++;
			}
		}
	}
	string data = writer.write(root);
	os << data;
	os.close();
	return true;
}

/**
 * @brief 实现WireHarnessSegments数组到我们设计的数据结构vector<CNode*>
 * @param graphData 输出vector<CNode*>
 * @return
 */
bool ExtractInfoFromWireHarnessSegmentsToNodes(WireHarnessSegmentPointerList pSegments, vector<CNode*>& nodes)
{
	if (pSegments.size() == 0)
	{
		return false;
	}
	//第一步，创建nodes数组，设置nodes中对象编号和动态数组下标一致
	for (int i = 0; i < pSegments.size() + 1; i++)  //一定满足nodes.size() == pSegments.size()+1
	{
		CNode* CurNode = new CNode;
		CurNode->SetNum(i);
		nodes.push_back(CurNode);
	}
	//第二步，遍历线束列表，提取点的信息并存入nodes中
	//【1】 根起点单独考虑
	//1.设置坐标
	nodes[pSegments[0]->GetStartNodeNum()]->SetCoord(Point2D(0.0, pSegments[0]->GetMainHarnessY()));
	//2.设置边列表
	CEdgeList* edge = new CEdgeList;
	edge->m_iEndnum = pSegments[0]->GetEndNodeNum();
	edge->m_fDiameter = pSegments[0]->GetRadius() * 2;
	edge->m_fLength = pSegments[0]->GetLength();
	nodes[pSegments[0]->GetStartNodeNum()]->AddEdge(edge);
	//3.设置结点类型
	nodes[pSegments[0]->GetStartNodeNum()]->SetType(1);
	//【2】 其他节点常规逻辑考虑
	for (int i = 0; i < pSegments.size(); i++)
	{
		int nIndex = pSegments[i]->GetEndNodeNum();//获取下标
		//1.设置坐标
		double coord[2];
		pSegments[i]->GetEndPoint(coord);
		nodes[nIndex]->SetCoord(Point2D(coord[0], coord[1]));
		//2.设置边列表（孩子结点和父结点都要放进去！但顺序上没有要求，并不要求小序号在前、大序号在后）
		CEdgeList* ToParentEdge = new CEdgeList;
		ToParentEdge->m_iEndnum = pSegments[i]->GetStartNodeNum();
		ToParentEdge->m_fDiameter = pSegments[i]->GetRadius() * 2;
		ToParentEdge->m_fLength = pSegments[i]->GetLength();
		nodes[nIndex]->AddEdge(ToParentEdge);
		for (int j = 0; j < pSegments[i]->GetChildrenCount(); j++)
		{
			CEdgeList* ToChildEdge = new CEdgeList;
			ToChildEdge->m_iEndnum = pSegments[i]->GetChild(j)->GetEndNodeNum();
			ToChildEdge->m_fDiameter = pSegments[i]->GetChild(j)->GetRadius() * 2;
			ToChildEdge->m_fLength = pSegments[i]->GetChild(j)->GetLength();
			nodes[nIndex]->AddEdge(ToChildEdge);
		}
		//3.设置结点类型
		int CurType = CalculateEndNodeType(pSegments[i], nodes);
		nodes[nIndex]->SetType(CurType);
	}
	return true;
}

//========================================================
// Function:根据线束段类型给终点设置type，为输出json做准备
// Author:罗睿明
// CreateTime:2023-06-30
//========================================================
int CalculateEndNodeType(WireHarnessSegmentPointer pSegment, vector<CNode*>& nodes)
{
	CNode* pNode = nodes[pSegment->GetEndNodeNum()];

	if (pSegment->m_bfrozen == false)
	{
		//负线板上级线束（不属于负线板）：起点0，终点2
		if (pSegment->GetChildrenCount() > 0 && pSegment->GetChild(0)->m_bfrozen == true)
		{
			return 2;
		}
		//普通线束：起点0，终点0；起点1，终点0
		else
		{
			return 0;
		}
	}
	else
	{
		//①主干线束：起点1，终点1
		if (pSegment->m_nNegativePlateNum == -1)
		{
			return 1;
		}
		//②负线板线束：起点3，终点3；起点2，终点3
		else
		{
			return 3;
		}
	}
}