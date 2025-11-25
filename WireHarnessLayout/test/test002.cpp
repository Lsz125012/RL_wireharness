#include "../globalfunctions.h"
#include "../WireHarnessSegment.h"
#include "../LayoutManagement.h"
#include "../NegativePlateLayoutManagement.h"
#include "test.h"

//==========================
//Function:测试角度约束
//Author:罗睿明
//CreateTime:2022.12.31
//==========================
void test002()
{
	/*WireHarnessSegmentPointer pSegments[7];
	std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	pSegments[0]->SetAngle(0);
	pSegments[0]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	pSegments[1]->SetAngle(0);
	pSegments[1]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	pSegments[2]->SetAngle(PI / 6);
	pSegments[2]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	pSegments[3]->SetAngle(2 * PI / 6);
	pSegments[3]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	pSegments[4]->SetAngle(3 * PI / 6);
	pSegments[4]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	pSegments[5]->SetAngle(4 * PI / 6);
	pSegments[5]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p6(new CWireHarnessSegment); pSegments[6] = p6;
	pSegments[6]->SetAngle(5 * PI / 6);
	pSegments[6]->SetLength(100);

	pSegments[0]->SetParent(NULL);
	pSegments[0]->AddChild(pSegments[1]);
	pSegments[1]->SetParent(pSegments[0]);

	pSegments[0]->AddChild(pSegments[2]);
	pSegments[2]->SetParent(pSegments[0]);

	pSegments[0]->AddChild(pSegments[3]);
	pSegments[3]->SetParent(pSegments[0]);

	pSegments[0]->AddChild(pSegments[4]);
	pSegments[4]->SetParent(pSegments[0]);

	pSegments[0]->AddChild(pSegments[5]);
	pSegments[5]->SetParent(pSegments[0]);

	pSegments[0]->AddChild(pSegments[6]);
	pSegments[6]->SetParent(pSegments[0]);*/

	/*WireHarnessSegmentPointer pSegments[6];
	std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	pSegments[0]->SetAngle(0);
	pSegments[0]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	pSegments[1]->SetAngle(PI/12);
	pSegments[1]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	pSegments[2]->SetAngle(PI / 4);
	pSegments[2]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	pSegments[3]->SetAngle(PI / 12);
	pSegments[3]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	pSegments[4]->SetAngle(PI / 3);
	pSegments[4]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	pSegments[5]->SetAngle(PI / 2);
	pSegments[5]->SetLength(40);


	pSegments[0]->SetParent(NULL);
	pSegments[0]->AddChild(pSegments[1]);
	pSegments[1]->SetParent(pSegments[0]);

	pSegments[1]->AddChild(pSegments[2]);
	pSegments[2]->SetParent(pSegments[1]);

	pSegments[2]->AddChild(pSegments[3]);
	pSegments[3]->SetParent(pSegments[2]);

	pSegments[3]->AddChild(pSegments[4]);
	pSegments[4]->SetParent(pSegments[3]);

	pSegments[3]->AddChild(pSegments[5]);
	pSegments[5]->SetParent(pSegments[3]);*/

//【次级主干策略效果案例】
	WireHarnessSegmentPointer pSegments[17];

	std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	pSegments[0]->SetAngle(0);
	pSegments[0]->SetLength(90);
	pSegments[0]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	pSegments[1]->SetAngle(0);
	pSegments[1]->SetLength(120);
	pSegments[1]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	pSegments[2]->SetAngle(0);
	pSegments[2]->SetLength(90);
	pSegments[2]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	pSegments[3]->SetAngle(30 * PI / 180);
	pSegments[3]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	pSegments[4]->SetAngle(30 * PI / 180);
	pSegments[4]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	pSegments[5]->SetAngle(0);
	pSegments[5]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p6(new CWireHarnessSegment); pSegments[6] = p6;
	pSegments[6]->SetAngle(-30 * PI / 180);
	pSegments[6]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p7(new CWireHarnessSegment); pSegments[7] = p7;
	pSegments[7]->SetAngle(30 * PI / 180);
	pSegments[7]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p8(new CWireHarnessSegment); pSegments[8] = p8;
	pSegments[8]->SetAngle(0);
	pSegments[8]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p9(new CWireHarnessSegment); pSegments[9] = p9;
	pSegments[9]->SetAngle(-30 * PI / 180);
	pSegments[9]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p10(new CWireHarnessSegment); pSegments[10] = p10;
	pSegments[10]->SetAngle(30 * PI / 180);
	pSegments[10]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p11(new CWireHarnessSegment); pSegments[11] = p11;
	pSegments[11]->SetAngle(0);
	pSegments[11]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p12(new CWireHarnessSegment); pSegments[12] = p12;
	pSegments[12]->SetAngle(-30 * PI / 180);
	pSegments[12]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p13(new CWireHarnessSegment); pSegments[13] = p13;
	pSegments[13]->SetAngle(30 * PI / 180);
	pSegments[13]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p14(new CWireHarnessSegment); pSegments[14] = p14;
	pSegments[14]->SetAngle(0 * PI / 180);
	pSegments[14]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p15(new CWireHarnessSegment); pSegments[15] = p15;
	pSegments[15]->SetAngle(-30 * PI / 180);
	pSegments[15]->SetLength(90);

	std::shared_ptr<CWireHarnessSegment> p16(new CWireHarnessSegment); pSegments[16] = p16;
	pSegments[16]->SetAngle(30 * PI / 180);
	pSegments[16]->SetLength(500);


	pSegments[0]->SetParent(NULL);
	pSegments[0]->AddChild(pSegments[1]);
	pSegments[1]->SetParent(pSegments[0]);

	pSegments[1]->AddChild(pSegments[2]);
	pSegments[2]->SetParent(pSegments[1]);

	pSegments[0]->AddChild(pSegments[3]);
	pSegments[3]->SetParent(pSegments[0]);

	pSegments[3]->AddChild(pSegments[4]);
	pSegments[4]->SetParent(pSegments[3]);

	pSegments[3]->AddChild(pSegments[5]);
	pSegments[5]->SetParent(pSegments[3]);

	pSegments[3]->AddChild(pSegments[6]);
	pSegments[6]->SetParent(pSegments[3]);

	pSegments[5]->AddChild(pSegments[7]);
	pSegments[7]->SetParent(pSegments[5]);

	pSegments[5]->AddChild(pSegments[8]);
	pSegments[8]->SetParent(pSegments[5]);

	pSegments[5]->AddChild(pSegments[9]);
	pSegments[9]->SetParent(pSegments[5]);

	pSegments[8]->AddChild(pSegments[10]);
	pSegments[10]->SetParent(pSegments[8]);

	pSegments[8]->AddChild(pSegments[11]);
	pSegments[11]->SetParent(pSegments[8]);

	pSegments[8]->AddChild(pSegments[12]);
	pSegments[12]->SetParent(pSegments[8]);

	pSegments[11]->AddChild(pSegments[13]);
	pSegments[13]->SetParent(pSegments[11]);

	pSegments[11]->AddChild(pSegments[14]);
	pSegments[14]->SetParent(pSegments[11]);

	pSegments[11]->AddChild(pSegments[15]);
	pSegments[15]->SetParent(pSegments[11]);

	pSegments[1]->AddChild(pSegments[16]);
	pSegments[16]->SetParent(pSegments[1]);















	CLayoutManagement layout;
	layout.SetSegmentTree(pSegments[0]);

	//=====before perform===== 
	printf("Before performing layout.........................\n");
	initgraph(1000, 840, SHOWCONSOLE);
	setorigin(300, 500);
	setaspectratio(0.9, 0.9);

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