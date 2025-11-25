#include "../globalfunctions.h"
#include "../WireHarnessSegment.h"
#include "../LayoutManagement.h"
#include "../NegativePlateLayoutManagement.h"
#include "test.h"

//==========================
//Function:测试交叉约束
//Author:罗睿明
//CreateTime:2022.12.31
//==========================
void test003()
{
	//initialization;

//【case1】小型案例
	//WireHarnessSegmentPointer pSegments[5];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//pSegments[1]->SetAngle(0);
	//pSegments[1]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//pSegments[2]->SetAngle(PI / 3);
	//pSegments[2]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	//pSegments[3]->SetAngle(160 * PI / 180);
	//pSegments[3]->SetLength(110);

	//std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	//pSegments[4]->SetAngle(120 * PI / 180);
	//pSegments[4]->SetLength(110);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

	//pSegments[1]->AddChild(pSegments[3]);
	//pSegments[3]->SetParent(pSegments[1]);

	//pSegments[1]->AddChild(pSegments[4]);
	//pSegments[4]->SetParent(pSegments[1]);



//【case2】大型案例
	WireHarnessSegmentPointer pSegments[24];
	std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	pSegments[0]->SetAngle(0);
	pSegments[0]->SetLength(50);

	std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	pSegments[1]->SetAngle(0);
	pSegments[1]->SetLength(300);

	std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	pSegments[2]->SetAngle(0);
	pSegments[2]->SetLength(80);

	std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	pSegments[3]->SetAngle(0);
	pSegments[3]->SetLength(200);

	std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	pSegments[4]->SetAngle(0);
	pSegments[4]->SetLength(190);

	std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	pSegments[5]->SetAngle(PI / 8);
	pSegments[5]->SetLength(150);

	std::shared_ptr<CWireHarnessSegment> p6(new CWireHarnessSegment); pSegments[6] = p6;
	pSegments[6]->SetAngle(0);
	pSegments[6]->SetLength(120);

	std::shared_ptr<CWireHarnessSegment> p7(new CWireHarnessSegment); pSegments[7] = p7;
	pSegments[7]->SetAngle(PI / 3);
	pSegments[7]->SetLength(130);

	std::shared_ptr<CWireHarnessSegment> p8(new CWireHarnessSegment); pSegments[8] = p8;
	pSegments[8]->SetAngle(PI / 3);
	pSegments[8]->SetLength(150);

	std::shared_ptr<CWireHarnessSegment> p9(new CWireHarnessSegment); pSegments[9] = p9;
	pSegments[9]->SetAngle(-PI / 4);
	pSegments[9]->SetLength(160);

	std::shared_ptr<CWireHarnessSegment> p10(new CWireHarnessSegment); pSegments[10] = p10;
	pSegments[10]->SetAngle(0);
	pSegments[10]->SetLength(130);

	std::shared_ptr<CWireHarnessSegment> p11(new CWireHarnessSegment); pSegments[11] = p11;
	pSegments[11]->SetAngle(PI / 6);
	pSegments[11]->SetLength(80);

	std::shared_ptr<CWireHarnessSegment> p12(new CWireHarnessSegment); pSegments[12] = p12;
	pSegments[12]->SetAngle(PI / 8);
	pSegments[12]->SetLength(80);

	std::shared_ptr<CWireHarnessSegment> p13(new CWireHarnessSegment); pSegments[13] = p13;
	pSegments[13]->SetAngle(0);
	pSegments[13]->SetLength(80);

	std::shared_ptr<CWireHarnessSegment> p14(new CWireHarnessSegment); pSegments[14] = p14;
	pSegments[14]->SetAngle(-PI / 8);
	pSegments[14]->SetLength(80);

	std::shared_ptr<CWireHarnessSegment> p15(new CWireHarnessSegment); pSegments[15] = p15;
	pSegments[15]->SetAngle(-PI / 6);
	pSegments[15]->SetLength(80);

	std::shared_ptr<CWireHarnessSegment> p16(new CWireHarnessSegment); pSegments[16] = p16;
	pSegments[16]->SetAngle(PI / 3);
	pSegments[16]->SetLength(150);

	std::shared_ptr<CWireHarnessSegment> p17(new CWireHarnessSegment); pSegments[17] = p17;
	pSegments[17]->SetAngle(PI / 4);
	pSegments[17]->SetLength(160);

	std::shared_ptr<CWireHarnessSegment> p18(new CWireHarnessSegment); pSegments[18] = p18;
	pSegments[18]->SetAngle(0);
	pSegments[18]->SetLength(140);

	std::shared_ptr<CWireHarnessSegment> p19(new CWireHarnessSegment); pSegments[19] = p19;
	pSegments[19]->SetAngle(0);
	pSegments[19]->SetLength(140);

	std::shared_ptr<CWireHarnessSegment> p20(new CWireHarnessSegment); pSegments[20] = p20;
	pSegments[20]->SetAngle(-PI / 3);
	pSegments[20]->SetLength(180);

	std::shared_ptr<CWireHarnessSegment> p21(new CWireHarnessSegment); pSegments[21] = p21;
	pSegments[21]->SetAngle(-PI / 12);
	pSegments[21]->SetLength(180);

	std::shared_ptr<CWireHarnessSegment> p22(new CWireHarnessSegment); pSegments[22] = p22;
	pSegments[22]->SetAngle(PI / 2 - PI / 180);
	pSegments[22]->SetLength(180);

	std::shared_ptr<CWireHarnessSegment> p23(new CWireHarnessSegment); pSegments[23] = p23;
	pSegments[23]->SetAngle(PI / 3);
	pSegments[23]->SetLength(180);

	pSegments[0]->SetParent(NULL);
	pSegments[0]->AddChild(pSegments[1]);
	pSegments[0]->AddChild(pSegments[5]);
	pSegments[1]->SetParent(pSegments[0]);
	pSegments[5]->SetParent(pSegments[0]);
	pSegments[5]->AddChild(pSegments[6]);
	pSegments[5]->AddChild(pSegments[7]);
	pSegments[6]->SetParent(pSegments[5]);
	pSegments[7]->SetParent(pSegments[5]);
	pSegments[7]->AddChild(pSegments[8]);
	pSegments[8]->SetParent(pSegments[7]);
	pSegments[6]->AddChild(pSegments[9]);
	pSegments[6]->AddChild(pSegments[10]);
	pSegments[9]->SetParent(pSegments[6]);
	pSegments[10]->SetParent(pSegments[6]);
	pSegments[10]->AddChild(pSegments[11]);
	pSegments[10]->AddChild(pSegments[12]);
	pSegments[10]->AddChild(pSegments[13]);
	pSegments[10]->AddChild(pSegments[14]);
	pSegments[10]->AddChild(pSegments[15]);
	pSegments[11]->SetParent(pSegments[10]);
	pSegments[12]->SetParent(pSegments[10]);
	pSegments[13]->SetParent(pSegments[10]);
	pSegments[14]->SetParent(pSegments[10]);
	pSegments[15]->SetParent(pSegments[10]);
	pSegments[1]->AddChild(pSegments[2]);
	pSegments[1]->AddChild(pSegments[16]);
	pSegments[16]->SetParent(pSegments[1]);
	pSegments[2]->SetParent(pSegments[1]);
	pSegments[16]->AddChild(pSegments[17]);
	pSegments[16]->AddChild(pSegments[18]);
	pSegments[17]->SetParent(pSegments[16]);
	pSegments[18]->SetParent(pSegments[16]);
	pSegments[18]->AddChild(pSegments[19]);
	pSegments[18]->AddChild(pSegments[20]);
	pSegments[19]->SetParent(pSegments[18]);
	pSegments[20]->SetParent(pSegments[18]);
	pSegments[2]->AddChild(pSegments[3]);
	pSegments[2]->AddChild(pSegments[21]);
	pSegments[3]->SetParent(pSegments[2]);
	pSegments[21]->SetParent(pSegments[2]);
	pSegments[3]->AddChild(pSegments[4]);
	pSegments[3]->AddChild(pSegments[22]);
	pSegments[4]->SetParent(pSegments[3]);
	pSegments[22]->SetParent(pSegments[3]);
	pSegments[22]->AddChild(pSegments[23]);
	pSegments[23]->SetParent(pSegments[22]);


//【case3】交叉陷入局部最小值
//WireHarnessSegmentPointer pSegments[7];
//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
//pSegments[0]->SetAngle(0);
//pSegments[0]->SetLength(100);
//
//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
//pSegments[1]->SetAngle(0);
//pSegments[1]->SetLength(200);
//
//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
//pSegments[2]->SetAngle(155 * PI / 180);
//pSegments[2]->SetLength(250);
//
//std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
//pSegments[3]->SetAngle(30 * PI / 180);
//pSegments[3]->SetLength(100);
////pSegments[3]->m_bfrozen = true;
//
//std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
//pSegments[4]->SetAngle(-30 * PI / 180);
//pSegments[4]->SetLength(100);
////pSegments[4]->m_bfrozen = true;
//
//std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
//pSegments[5]->SetAngle(15 * PI / 180);
//pSegments[5]->SetLength(100);
////pSegments[5]->m_bfrozen = true;
//
//std::shared_ptr<CWireHarnessSegment> p6(new CWireHarnessSegment); pSegments[6] = p6;
//pSegments[6]->SetAngle(-30 * PI / 180);
//pSegments[6]->SetLength(100);
////pSegments[6]->m_bfrozen = true;
//
//pSegments[0]->SetParent(NULL);
//pSegments[0]->AddChild(pSegments[1]);
//pSegments[1]->SetParent(pSegments[0]);
//
//pSegments[1]->AddChild(pSegments[2]);
//pSegments[2]->SetParent(pSegments[1]);
//
//pSegments[0]->AddChild(pSegments[3]);
//pSegments[3]->SetParent(pSegments[0]);
//
//pSegments[3]->AddChild(pSegments[4]);
//pSegments[4]->SetParent(pSegments[3]);
//
//pSegments[4]->AddChild(pSegments[5]);
//pSegments[5]->SetParent(pSegments[4]);
//
//pSegments[5]->AddChild(pSegments[6]);
//pSegments[6]->SetParent(pSegments[5]);

//【case4】交叉陷入局部最小值
	//WireHarnessSegmentPointer pSegments[5];
// std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
//pSegments[0]->SetAngle(0);
//pSegments[0]->SetLength(100);

// std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
//pSegments[1]->SetAngle(0);
//pSegments[1]->SetLength(200);

// std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
//pSegments[2]->SetAngle(60 * PI / 180);
//pSegments[2]->SetLength(150);

// std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
//pSegments[3]->SetAngle(30 * PI / 180);
//pSegments[3]->SetLength(100);

// std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
//pSegments[4]->SetAngle(-30 * PI / 180);
//pSegments[4]->SetLength(200);


//pSegments[0]->SetParent(NULL);
//pSegments[0]->AddChild(pSegments[1]);
//pSegments[1]->SetParent(pSegments[0]);

//pSegments[1]->AddChild(pSegments[2]);
//pSegments[2]->SetParent(pSegments[1]);

//pSegments[0]->AddChild(pSegments[3]);
//pSegments[3]->SetParent(pSegments[0]);

//pSegments[3]->AddChild(pSegments[4]);
//pSegments[4]->SetParent(pSegments[3]);

//【case5】交叉判断
	//WireHarnessSegmentPointer pSegments[6];
//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
//pSegments[0]->SetAngle(0);
//pSegments[0]->SetLength(100);

// std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
//pSegments[1]->SetAngle(0);
//pSegments[1]->SetLength(100);

// std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
//pSegments[2]->SetAngle(90 * PI / 180);
//pSegments[2]->SetLength(100);

// std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
//pSegments[3]->SetAngle(- 90 * PI / 180);
//pSegments[3]->SetLength(100);

// std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
//pSegments[4]->SetAngle(90 * PI / 180);
//pSegments[4]->SetLength(200);

// std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
//pSegments[5]->SetAngle(-15 * PI / 180);
//pSegments[5]->SetLength(100);



//pSegments[0]->SetParent(NULL);
//pSegments[0]->AddChild(pSegments[1]);
//pSegments[1]->SetParent(pSegments[0]);

//pSegments[0]->AddChild(pSegments[2]);
//pSegments[2]->SetParent(pSegments[0]);

//pSegments[2]->AddChild(pSegments[3]);
//pSegments[3]->SetParent(pSegments[2]);

//pSegments[3]->AddChild(pSegments[5]);
//pSegments[5]->SetParent(pSegments[3]);

//pSegments[1]->AddChild(pSegments[4]);
//pSegments[4]->SetParent(pSegments[1]);


	CLayoutManagement layout;
	layout.SetSegmentTree(pSegments[0]);

	//=====before perform===== 
	printf("Before performing layout.........................\n");
	initgraph(1000, 840, SHOWCONSOLE);
	setorigin(300, 500);
	setaspectratio(0.7, -0.7);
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