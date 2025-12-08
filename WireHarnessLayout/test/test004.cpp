#include "../globalfunctions.h"
#include "../WireHarnessSegment.h"
#include "../LayoutManagement.h"
#include "../NegativePlateLayoutManagement.h"
#include "test.h"

//==========================
//Function:测试全局约束
//Author:罗睿明
//CreateTime:2022.12.31
//==========================
void test004()
{
	//initialization;

//【case1】//全局测试(密集)：不包含边界测试
	WireHarnessSegmentPointer pSegments[23];
	std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	pSegments[0]->SetAngle(0);
	pSegments[0]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	pSegments[1]->SetAngle(0);
	pSegments[1]->SetLength(120);

	std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	pSegments[2]->SetAngle(15 * PI / 180);
	pSegments[2]->SetLength(80);

	std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	pSegments[3]->SetAngle(150 * PI / 180);
	pSegments[3]->SetLength(80);

	std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	pSegments[4]->SetAngle(-150 * PI / 180);
	pSegments[4]->SetLength(250);

	std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	pSegments[5]->SetAngle(0);
	pSegments[5]->SetLength(80);

	std::shared_ptr<CWireHarnessSegment> p6(new CWireHarnessSegment); pSegments[6] = p6;
	pSegments[6]->SetAngle(0);
	pSegments[6]->SetLength(80);

	std::shared_ptr<CWireHarnessSegment> p7(new CWireHarnessSegment); pSegments[7] = p7;
	pSegments[7]->SetAngle(0);
	pSegments[7]->SetLength(60);

	std::shared_ptr<CWireHarnessSegment> p8(new CWireHarnessSegment); pSegments[8] = p8;
	pSegments[8]->SetAngle(0);
	pSegments[8]->SetLength(150);

	std::shared_ptr<CWireHarnessSegment> p9(new CWireHarnessSegment); pSegments[9] = p9;
	pSegments[9]->SetAngle(75 * PI / 180);
	pSegments[9]->SetLength(110);

	std::shared_ptr<CWireHarnessSegment> p10(new CWireHarnessSegment); pSegments[10] = p10;
	pSegments[10]->SetAngle(75 * PI / 180);
	pSegments[10]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p11(new CWireHarnessSegment); pSegments[11] = p11;
	pSegments[11]->SetAngle(-130 * PI / 180);
	pSegments[11]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p12(new CWireHarnessSegment); pSegments[12] = p12;
	pSegments[12]->SetAngle(-75 * PI / 180);
	pSegments[12]->SetLength(80);

	std::shared_ptr<CWireHarnessSegment> p13(new CWireHarnessSegment); pSegments[13] = p13;
	pSegments[13]->SetAngle(-150 * PI / 180);
	pSegments[13]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p14(new CWireHarnessSegment); pSegments[14] = p14;
	pSegments[14]->SetAngle(-90 * PI / 180);
	pSegments[14]->SetLength(240);

	std::shared_ptr<CWireHarnessSegment> p15(new CWireHarnessSegment); pSegments[15] = p15;
	pSegments[15]->SetAngle(75 * PI / 180);
	pSegments[15]->SetLength(150);

	std::shared_ptr<CWireHarnessSegment> p16(new CWireHarnessSegment); pSegments[16] = p16;
	pSegments[16]->SetAngle(-90 * PI / 180);
	pSegments[16]->SetLength(60);

	std::shared_ptr<CWireHarnessSegment> p17(new CWireHarnessSegment); pSegments[17] = p17;
	pSegments[17]->SetAngle(120 * PI / 180);
	pSegments[17]->SetLength(180);

	std::shared_ptr<CWireHarnessSegment> p18(new CWireHarnessSegment); pSegments[18] = p18;
	pSegments[18]->SetAngle(0);
	pSegments[18]->SetLength(60);

	std::shared_ptr<CWireHarnessSegment> p19(new CWireHarnessSegment); pSegments[19] = p19;
	pSegments[19]->SetAngle(-30 * PI / 180);
	pSegments[19]->SetLength(60);

	std::shared_ptr<CWireHarnessSegment> p20(new CWireHarnessSegment); pSegments[20] = p20;
	pSegments[20]->SetAngle(-60 * PI / 180);
	pSegments[20]->SetLength(60);

	std::shared_ptr<CWireHarnessSegment> p21(new CWireHarnessSegment); pSegments[21] = p21;
	pSegments[21]->SetAngle(30 * PI / 180);
	pSegments[21]->SetLength(60);

	std::shared_ptr<CWireHarnessSegment> p22(new CWireHarnessSegment); pSegments[22] = p22;
	pSegments[22]->SetAngle(60 * PI / 180);
	pSegments[22]->SetLength(60);

	pSegments[0]->SetParent(NULL);
	pSegments[0]->AddChild(pSegments[1]);
	pSegments[1]->SetParent(pSegments[0]);

	pSegments[0]->AddChild(pSegments[2]);
	pSegments[2]->SetParent(pSegments[0]);

	pSegments[2]->AddChild(pSegments[3]);
	pSegments[3]->SetParent(pSegments[2]);

	pSegments[3]->AddChild(pSegments[4]);
	pSegments[4]->SetParent(pSegments[3]);

	pSegments[1]->AddChild(pSegments[5]);
	pSegments[5]->SetParent(pSegments[1]);

	pSegments[5]->AddChild(pSegments[6]);
	pSegments[6]->SetParent(pSegments[5]);

	pSegments[6]->AddChild(pSegments[7]);
	pSegments[7]->SetParent(pSegments[6]);

	pSegments[7]->AddChild(pSegments[8]);
	pSegments[8]->SetParent(pSegments[7]);

	pSegments[1]->AddChild(pSegments[9]);
	pSegments[9]->SetParent(pSegments[1]);

	pSegments[9]->AddChild(pSegments[10]);
	pSegments[10]->SetParent(pSegments[9]);

	pSegments[9]->AddChild(pSegments[11]);
	pSegments[11]->SetParent(pSegments[9]);

	pSegments[5]->AddChild(pSegments[15]);
	pSegments[15]->SetParent(pSegments[5]);

	pSegments[15]->AddChild(pSegments[16]);
	pSegments[16]->SetParent(pSegments[15]);

	pSegments[6]->AddChild(pSegments[12]);
	pSegments[12]->SetParent(pSegments[6]);

	pSegments[7]->AddChild(pSegments[13]);
	pSegments[13]->SetParent(pSegments[7]);

	pSegments[13]->AddChild(pSegments[14]);
	pSegments[14]->SetParent(pSegments[13]);

	pSegments[7]->AddChild(pSegments[17]);
	pSegments[17]->SetParent(pSegments[7]);

	pSegments[17]->AddChild(pSegments[18]);
	pSegments[18]->SetParent(pSegments[17]);

	pSegments[17]->AddChild(pSegments[19]);
	pSegments[19]->SetParent(pSegments[17]);

	pSegments[17]->AddChild(pSegments[20]);
	pSegments[20]->SetParent(pSegments[17]);

	pSegments[17]->AddChild(pSegments[21]);
	pSegments[21]->SetParent(pSegments[17]);

	pSegments[17]->AddChild(pSegments[22]);
	pSegments[22]->SetParent(pSegments[17]);

//【case2】//全局测试(稀疏)：不包含边界测试
	//WireHarnessSegmentPointer pSegments[23];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//pSegments[1]->SetAngle(0);
	//pSegments[1]->SetLength(120);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//pSegments[2]->SetAngle(15 * PI / 180);
	//pSegments[2]->SetLength(80);

	//std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	//pSegments[3]->SetAngle(150 * PI / 180);
	//pSegments[3]->SetLength(80);

	//std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	//pSegments[4]->SetAngle(-150 * PI / 180);
	//pSegments[4]->SetLength(250);

	//std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	//pSegments[5]->SetAngle(0);
	//pSegments[5]->SetLength(160);

	//std::shared_ptr<CWireHarnessSegment> p6(new CWireHarnessSegment); pSegments[6] = p6;
	//pSegments[6]->SetAngle(0);
	//pSegments[6]->SetLength(160);

	//std::shared_ptr<CWireHarnessSegment> p7(new CWireHarnessSegment); pSegments[7] = p7;
	//pSegments[7]->SetAngle(0);
	//pSegments[7]->SetLength(120);

	//std::shared_ptr<CWireHarnessSegment> p8(new CWireHarnessSegment); pSegments[8] = p8;
	//pSegments[8]->SetAngle(0);
	//pSegments[8]->SetLength(150);

	//std::shared_ptr<CWireHarnessSegment> p9(new CWireHarnessSegment); pSegments[9] = p9;
	//pSegments[9]->SetAngle(75 * PI / 180);
	//pSegments[9]->SetLength(110);

	//std::shared_ptr<CWireHarnessSegment> p10(new CWireHarnessSegment); pSegments[10] = p10;
	//pSegments[10]->SetAngle(75 * PI / 180);
	//pSegments[10]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p11(new CWireHarnessSegment); pSegments[11] = p11;
	//pSegments[11]->SetAngle(-130 * PI / 180);
	//pSegments[11]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p12(new CWireHarnessSegment); pSegments[12] = p12;
	//pSegments[12]->SetAngle(-75 * PI / 180);
	//pSegments[12]->SetLength(80);

	//std::shared_ptr<CWireHarnessSegment> p13(new CWireHarnessSegment); pSegments[13] = p13;
	//pSegments[13]->SetAngle(-150 * PI / 180);
	//pSegments[13]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p14(new CWireHarnessSegment); pSegments[14] = p14;
	//pSegments[14]->SetAngle(-90 * PI / 180);
	//pSegments[14]->SetLength(50);

	//std::shared_ptr<CWireHarnessSegment> p15(new CWireHarnessSegment); pSegments[15] = p15;
	//pSegments[15]->SetAngle(75 * PI / 180);
	//pSegments[15]->SetLength(150);

	//std::shared_ptr<CWireHarnessSegment> p16(new CWireHarnessSegment); pSegments[16] = p16;
	//pSegments[16]->SetAngle(-90 * PI / 180);
	//pSegments[16]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p17(new CWireHarnessSegment); pSegments[17] = p17;
	//pSegments[17]->SetAngle(120 * PI / 180);
	//pSegments[17]->SetLength(180);

	//std::shared_ptr<CWireHarnessSegment> p18(new CWireHarnessSegment); pSegments[18] = p18;
	//pSegments[18]->SetAngle(0);
	//pSegments[18]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p19(new CWireHarnessSegment); pSegments[19] = p19;
	//pSegments[19]->SetAngle(-30 * PI / 180);
	//pSegments[19]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p20(new CWireHarnessSegment); pSegments[20] = p20;
	//pSegments[20]->SetAngle(-60 * PI / 180);
	//pSegments[20]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p21(new CWireHarnessSegment); pSegments[21] = p21;
	//pSegments[21]->SetAngle(30 * PI / 180);
	//pSegments[21]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p22(new CWireHarnessSegment); pSegments[22] = p22;
	//pSegments[22]->SetAngle(60 * PI / 180);
	//pSegments[22]->SetLength(60);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

	//pSegments[2]->AddChild(pSegments[3]);
	//pSegments[3]->SetParent(pSegments[2]);

	//pSegments[3]->AddChild(pSegments[4]);
	//pSegments[4]->SetParent(pSegments[3]);

	//pSegments[1]->AddChild(pSegments[5]);
	//pSegments[5]->SetParent(pSegments[1]);

	//pSegments[5]->AddChild(pSegments[6]);
	//pSegments[6]->SetParent(pSegments[5]);

	//pSegments[6]->AddChild(pSegments[7]);
	//pSegments[7]->SetParent(pSegments[6]);

	//pSegments[7]->AddChild(pSegments[8]);
	//pSegments[8]->SetParent(pSegments[7]);

	//pSegments[1]->AddChild(pSegments[9]);
	//pSegments[9]->SetParent(pSegments[1]);

	//pSegments[9]->AddChild(pSegments[10]);
	//pSegments[10]->SetParent(pSegments[9]);

	//pSegments[9]->AddChild(pSegments[11]);
	//pSegments[11]->SetParent(pSegments[9]);

	//pSegments[5]->AddChild(pSegments[15]);
	//pSegments[15]->SetParent(pSegments[5]);

	//pSegments[15]->AddChild(pSegments[16]);
	//pSegments[16]->SetParent(pSegments[15]);

	//pSegments[6]->AddChild(pSegments[12]);
	//pSegments[12]->SetParent(pSegments[6]);

	//pSegments[7]->AddChild(pSegments[13]);
	//pSegments[13]->SetParent(pSegments[7]);

	//pSegments[13]->AddChild(pSegments[14]);
	//pSegments[14]->SetParent(pSegments[13]);

	//pSegments[7]->AddChild(pSegments[17]);
	//pSegments[17]->SetParent(pSegments[7]);

	//pSegments[17]->AddChild(pSegments[18]);
	//pSegments[18]->SetParent(pSegments[17]);

	//pSegments[17]->AddChild(pSegments[19]);
	//pSegments[19]->SetParent(pSegments[17]);

	//pSegments[17]->AddChild(pSegments[20]);
	//pSegments[20]->SetParent(pSegments[17]);

	//pSegments[17]->AddChild(pSegments[21]);
	//pSegments[21]->SetParent(pSegments[17]);

	//pSegments[17]->AddChild(pSegments[22]);
	//pSegments[22]->SetParent(pSegments[17]);

//【case3】angle + distance小型案例测试
	//WireHarnessSegmentPointer pSegments[6];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//pSegments[1]->SetAngle(PI/2);
	//pSegments[1]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//pSegments[2]->SetAngle(-PI/2);
	//pSegments[2]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	//pSegments[3]->SetAngle(0);
	//pSegments[3]->SetLength(100);


	//std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	//pSegments[4]->SetAngle(0);
	//pSegments[4]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	//pSegments[5]->SetAngle(PI/2);
	//pSegments[5]->SetLength(100);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[1]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[1]);

	//pSegments[2]->AddChild(pSegments[3]);
	//pSegments[3]->SetParent(pSegments[2]);

	//pSegments[0]->AddChild(pSegments[4]);
	//pSegments[4]->SetParent(pSegments[0]);

	//pSegments[4]->AddChild(pSegments[5]);
	//pSegments[5]->SetParent(pSegments[4]);


	CLayoutManagement layout;
	layout.SetSegmentTree(pSegments[0]);

	//=====before perform===== 
	printf("Before performing layout.........................\n");
	initgraph(1000, 840, SHOWCONSOLE);
	setorigin(100, 500);
	setaspectratio(1.0, -1.0);
	//setaspectratio(1, -1);

	cout << "After initialization, show the initial result:" << endl;
	EasyXLinePaint(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	//ShowHarnessSegmentTree(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	char pause = getchar();

	//=====NegativePlatePerforming=====
	printf("NegativePlatePerform layout.............................\n");
	WireHarnessSegmentPointer Root = pSegments[0];
	CNegativePlateLayoutManagement negativeplatelayout;
	negativeplatelayout.NegativePlateLayout(Root);//负线板布局

	printf("After NegativePlatePerform, show the result.............................\n");
	EasyXLinePaint(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	//ShowHarnessSegmentTree(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	pause = getchar();

	//=====Performing=====
	printf("Perform layout.............................\n");
	layout.PerformSGD();

	//=====after perform=====
	printf("After performing layout.........................\n");

	cout << "waiting for the graphshow........................." << endl;
	char final_pause; cin >> final_pause;//暂停查看最终结果
	_getch();
	closegraph();
}


//====================================
//Function:测试成都公司实际案例的代码
//Author:罗睿明
//CreateTime:2022.01.08
//====================================
void jsontest()
{
	printf("Before performing layout.........................\n");

	//第一步，读取json文件，建立Nodes列表
	vector<CNode*> CNodeList;

	//char path[] = "./data/test-6-21/v3.json";	
	//char path[] = "./data/test-6-21/D2236910_FB_A.1_1.CATDrawing.json";
	//char path[] = "./data/test-6-21/D2236911_FB_A.1_2.CATDrawing.json";
	//char path[] = "./data/test-6-21/D2236913_FB_A.1_2.CATDrawing.json";
	//char path[] = "./data/test-6-21/D2236914_FB_A.1_2.CATDrawing.json";
	char path[] = "./data/test-6-21/X223684000-H000-001111_FB_A.1_1.json";
	//char path[] = "./data/test-6-21/wire_harness_30_segments.json";
	//char path[] = "./data/test-6-21/layout_017.json"; 
	//char path[] = "./data/test-6-21/wire_layouts_10/Layout_10.json";

	//char path[] = "./data/OutputResult.json";
	vector<EdgeIdentifying> EdgeRectangles;
	vector<PointIdentifying>PointRectangles;
	CNodeList = LoadJsonToNodes(path, EdgeRectangles, PointRectangles);

	//第二步，创建线束段列表，并利用点信息生成线束段
	WireHarnessSegmentPointerList pSegments;//vector动态指针数组
	ExtractInfoFromNodesToWireHarnessSegments(CNodeList, pSegments, EdgeRectangles, PointRectangles);

	//第三步，初始布局展示
	CLayoutManagement layout;
	layout.SetSegmentTree(pSegments[0]);
	WireHarnessSegmentPointer* pRoot = &pSegments[0];

	initgraph(4000, 1000, SHOWCONSOLE);
	setorigin(150, 500);
	setaspectratio(0.28, -0.28);

	layout.MarkAccordingToBreakingConstraint();
	EasyXLinePaint(pRoot, pSegments.size());
	ShowHarnessSegmentTree(pRoot, pSegments.size());
	printf("After initialization, show the initial result.................\n");
	char pause; cin >> pause;

	//第四步，负线板局部布局并展示结果
	WireHarnessSegmentPointer Root = pSegments[0];
	CNegativePlateLayoutManagement negativeplatelayout;
	negativeplatelayout.NegativePlateLayout(Root);

	layout.MarkAccordingToBreakingConstraint();
	EasyXLinePaint(pRoot, pSegments.size());
	printf("After NegativePlatePerform, show the result.............................\n");

	//第五步，开始逐轮布局
	printf("Perform layout.............................\n");
	layout.PerformSGD();


	//第六步，处理负线板内部点矩形框排布问题
	negativeplatelayout.HandleAllRectangleInsideCross();

	//第七步，插入标注框并且进行优化
	layout.InsertRectangleBoxAll();

	//第八步，展示最终结果
	layout.MarkAccordingToBreakingConstraint();//标记
	EasyXLinePaint(pRoot, pSegments.size());
	printf("After perform layout, show the best result.......................\n");
	char last_pause; cin >> last_pause;
	_getch();
	closegraph();

	//第九步，数据结构转化（线束段到点）
	vector<CNode*> OutputNodeList;
	ExtractInfoFromWireHarnessSegmentsToNodes(pSegments, OutputNodeList);

	//第十步，将调整后的点信息输出
	char outpath[] = "./data/OutputResult.json";
	SaveNodesToJson(outpath, OutputNodeList, pSegments);

}
//====================================
//Function:纯SGD直接读取布局
//Author:刘世钊
//CreateTime:2025.11.21
//====================================
void layTest()
{
	// ===== 统一指定 JSON 文件路径 =====
	const std::string jsonFilePath = "./data/test-6-21/layout_023.json";

	// ===== 读取 JSON 文件 =====
	Json::Value layoutData;
	std::ifstream ifs(jsonFilePath);
	if (!ifs.is_open()) {
		std::cerr << "Failed to open JSON file: " << jsonFilePath << std::endl;
		return;
	}

	Json::Reader reader;
	bool parsingSuccessful = reader.parse(ifs, layoutData, false); // 第三个参数 false 表示不收集注释
	if (!parsingSuccessful) {
		std::cerr << "Failed to parse JSON file: " << jsonFilePath << std::endl;
		std::cerr << "Reader returns: " << std::endl;
		// 老版本 Json::Reader 没有 getFormattedErrorMessages，直接输出对象即可
		return;
	}

	printf("Before performing layout.........................\n");

	// ===== 构建线束段对象 =====
	WireHarnessSegmentPointer pSegments[30];
	for (auto& seg : layoutData["segments"]) {
		std::shared_ptr<CWireHarnessSegment> p(new CWireHarnessSegment);

		int id = seg["id"].asInt();
		int parent = seg["parent"].asInt();
		double angle = seg["angle"].asDouble() * PI / 180.0;
		double length = seg["length"].asDouble();

		pSegments[id] = p;
		pSegments[id]->SetAngle(angle);
		pSegments[id]->SetLength(length);

		if (parent == -1) {
			pSegments[id]->SetParent(NULL);
		}
		else {
			pSegments[id]->SetParent(pSegments[parent]);
			pSegments[parent]->AddChild(pSegments[id]);
		}
	}
	CLayoutManagement layout;
	layout.SetSegmentTree(pSegments[0]);

	// ===== 绘制初始结构 =====
	initgraph(4000, 1000, SHOWCONSOLE);
	setorigin(150, 500);
	setaspectratio(0.28, -0.28);

	std::cout << "After initialization, show the initial result:" << std::endl;
	layout.MarkAccordingToBreakingConstraint();
	EasyXLinePaint(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	ShowHarnessSegmentTree(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	char pause; cin >> pause;

	// ===== NegativePlatePerforming =====
	printf("NegativePlatePerform layout.............................\n");
	WireHarnessSegmentPointer Root = pSegments[0];
	CNegativePlateLayoutManagement negativeplatelayout;
	negativeplatelayout.NegativePlateLayout(Root); // 负线板布局

	printf("After NegativePlatePerform, show the result.............................\n");
	layout.MarkAccordingToBreakingConstraint();
	EasyXLinePaint(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	ShowHarnessSegmentTree(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));

	// ===== Performing (SGD + RL) =====
	printf("Perform layout.............................\n");
	layout.PerformSGD();
	

	// ===== after perform =====
	printf("After performing layout.........................\n");
	std::cout << "waiting for the graphshow........................." << std::endl;
	EasyXLinePaint(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	cin >> pause;
}

//====================================
//Function:测试通信案例
//Author:刘世钊
//CreateTime:2025.11.12
//====================================
void socketest(const Json::Value& layoutData)
{
	printf("Before performing layout.........................\n");

	//第一步，读取json文件，建立Nodes列表
	vector<CNode*> CNodeList;

	//char path[] = "./data/OutputResult.json";
	vector<EdgeIdentifying> EdgeRectangles;
	vector<PointIdentifying>PointRectangles;
	CNodeList = LoadJsonDataToNodes(layoutData, EdgeRectangles, PointRectangles);

	//第二步，创建线束段列表，并利用点信息生成线束段
	WireHarnessSegmentPointerList pSegments;//vector动态指针数组
	ExtractInfoFromNodesToWireHarnessSegments(CNodeList, pSegments, EdgeRectangles, PointRectangles);

	//第三步，初始布局展示
	CLayoutManagement layout;
	layout.SetSegmentTree(pSegments[0]);
	WireHarnessSegmentPointer* pRoot = &pSegments[0];

	initgraph(4000, 1000, SHOWCONSOLE);
	setorigin(150, 500);
	setaspectratio(0.28, -0.28);

	layout.MarkAccordingToBreakingConstraint();
	EasyXLinePaint(pRoot, pSegments.size());
	ShowHarnessSegmentTree(pRoot, pSegments.size());
	printf("After initialization, show the initial result.................\n");
	char pause; cin >> pause;

	//第四步，负线板局部布局并展示结果
	WireHarnessSegmentPointer Root = pSegments[0];
	CNegativePlateLayoutManagement negativeplatelayout;
	negativeplatelayout.NegativePlateLayout(Root);

	layout.MarkAccordingToBreakingConstraint();
	EasyXLinePaint(pRoot, pSegments.size());
	printf("After NegativePlatePerform, show the result.............................\n");

	//第五步，开始逐轮布局
	printf("Perform layout.............................\n");
	layout.PerformSGD();


	//第六步，处理负线板内部点矩形框排布问题
	negativeplatelayout.HandleAllRectangleInsideCross();

	//第七步，插入标注框并且进行优化
	layout.InsertRectangleBoxAll();

	//第八步，展示最终结果
	layout.MarkAccordingToBreakingConstraint();//标记
	EasyXLinePaint(pRoot, pSegments.size());
	printf("After perform layout, show the best result.......................\n");
	char last_pause; cin >> last_pause;
	_getch();
	closegraph();

	//第九步，数据结构转化（线束段到点）
	vector<CNode*> OutputNodeList;
	ExtractInfoFromWireHarnessSegmentsToNodes(pSegments, OutputNodeList);

	//第十步，将调整后的点信息输出
	char outpath[] = "./data/OutputResult.json";
	SaveNodesToJson(outpath, OutputNodeList, pSegments);

}
//====================================
//Function:测试通信案例
//Author:刘世钊
//CreateTime:2025.11.12
//====================================
void socketestRL(const Json::Value& layoutData)
{
	printf("Before performing layout.........................\n");

	//第一步，读取json文件，建立Nodes列表
	vector<CNode*> CNodeList;

	//char path[] = "./data/OutputResult.json";
	vector<EdgeIdentifying> EdgeRectangles;
	vector<PointIdentifying>PointRectangles;
	CNodeList = LoadJsonDataToNodes(layoutData, EdgeRectangles, PointRectangles);

	//第二步，创建线束段列表，并利用点信息生成线束段
	WireHarnessSegmentPointerList pSegments;//vector动态指针数组
	ExtractInfoFromNodesToWireHarnessSegments(CNodeList, pSegments, EdgeRectangles, PointRectangles);

	//第三步，初始布局展示
	CLayoutManagement layout;
	layout.SetSegmentTree(pSegments[0]);
	WireHarnessSegmentPointer* pRoot = &pSegments[0];

	initgraph(4000, 1000, SHOWCONSOLE);
	setorigin(150, 500);
	setaspectratio(0.28, -0.28);

	layout.MarkAccordingToBreakingConstraintNum();
	EasyXLinePaint(pRoot, pSegments.size());
	ShowHarnessSegmentTree(pRoot, pSegments.size());
	printf("After initialization, show the initial result.................\n");
	char pause; cin >> pause;

	//第四步，负线板局部布局并展示结果
	WireHarnessSegmentPointer Root = pSegments[0];
	CNegativePlateLayoutManagement negativeplatelayout;
	negativeplatelayout.NegativePlateLayout(Root);

	layout.MarkAccordingToBreakingConstraintNum();
	EasyXLinePaint(pRoot, pSegments.size());
	printf("After NegativePlatePerform, show the result.............................\n");

	//第五步，开始逐轮布局
	printf("Perform layout.............................\n");
	layout.PerformSGDRL();


	//第六步，处理负线板内部点矩形框排布问题
	negativeplatelayout.HandleAllRectangleInsideCross();

	//第七步，插入标注框并且进行优化
	layout.InsertRectangleBoxAll();

	//第八步，展示最终结果
	layout.MarkAccordingToBreakingConstraintNum();//标记
	EasyXLinePaint(pRoot, pSegments.size());
	printf("After perform layout, show the best result.......................\n");
	char last_pause; cin >> last_pause;
	_getch();
	closegraph();

	//第九步，数据结构转化（线束段到点）
	vector<CNode*> OutputNodeList;
	ExtractInfoFromWireHarnessSegmentsToNodes(pSegments, OutputNodeList);

	//第十步，将调整后的点信息输出
	char outpath[] = "./data/OutputResult.json";
	SaveNodesToJson(outpath, OutputNodeList, pSegments);

}