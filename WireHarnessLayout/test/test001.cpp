#include "../globalfunctions.h"
#include "../WireHarnessSegment.h"
#include "../LayoutManagement.h"
#include "../NegativePlateLayoutManagement.h"
#include "test.h"

//======================================
//Function:测试距离约束
//Author:罗睿明
//CreateTime:2022.12.28
//======================================
void test001()
{
	//initialization;

//【case1】
	//WireHarnessSegmentPointer pSegments[6];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(80);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//pSegments[1]->SetAngle(170 * PI / 180);
	//pSegments[1]->SetLength(80);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//pSegments[2]->SetAngle(-160 * PI / 180);
	//pSegments[2]->SetLength(80);

	//std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	//pSegments[3]->SetAngle(0);
	//pSegments[3]->SetLength(80);

	//std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	//pSegments[4]->SetAngle(PI / 2);
	//pSegments[4]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	//pSegments[5]->SetAngle(PI / 2);
	//pSegments[5]->SetLength(300);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[1]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[1]);

	//pSegments[0]->AddChild(pSegments[3]);
	//pSegments[3]->SetParent(pSegments[0]);

	//pSegments[3]->AddChild(pSegments[4]);
	//pSegments[4]->SetParent(pSegments[3]);

	//pSegments[4]->AddChild(pSegments[5]);
	//pSegments[5]->SetParent(pSegments[4]);


//【case2】
	//WireHarnessSegmentPointer pSegments[2];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(40);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//pSegments[1]->SetAngle(150 * PI / 180);
	//pSegments[1]->SetLength(40);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);



//【case3】
	//WireHarnessSegmentPointer pSegments[3];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(80);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//pSegments[1]->SetAngle(170 * PI / 180);
	//pSegments[1]->SetLength(80);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//pSegments[2]->SetAngle(-160 * PI / 180);
	//pSegments[2]->SetLength(80);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[1]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[1]);

//【case4】
	WireHarnessSegmentPointer pSegments[24];
	std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	pSegments[0]->SetAngle(0);
	pSegments[0]->SetLength(50);
	pSegments[0]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	pSegments[1]->SetAngle(0);
	pSegments[1]->SetLength(300);
	pSegments[1]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	pSegments[2]->SetAngle(0);
	pSegments[2]->SetLength(80);
	pSegments[2]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	pSegments[3]->SetAngle(0);
	pSegments[3]->SetLength(200);
	pSegments[3]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	pSegments[4]->SetAngle(0);
	pSegments[4]->SetLength(190);
	pSegments[4]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	pSegments[5]->SetAngle(PI / 3);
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
	

	//【case5】
	//WireHarnessSegmentPointer pSegments[8];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//pSegments[1]->SetAngle(0);
	//pSegments[1]->SetLength(120);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//pSegments[2]->SetAngle(PI / 12);
	//pSegments[2]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	//pSegments[3]->SetAngle(5*PI / 12);
	//pSegments[3]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	//pSegments[4]->SetAngle(-PI / 12);
	//pSegments[4]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	//pSegments[5]->SetAngle(-5*PI / 12);
	//pSegments[5]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p6(new CWireHarnessSegment); pSegments[6] = p6;
	//pSegments[6]->SetAngle(-PI/2);
	//pSegments[6]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p7(new CWireHarnessSegment); pSegments[7] = p7;
	//pSegments[7]->SetAngle(PI / 2);
	//pSegments[7]->SetLength(60);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

	//pSegments[2]->AddChild(pSegments[3]);
	//pSegments[3]->SetParent(pSegments[2]);

	//pSegments[0]->AddChild(pSegments[4]);
	//pSegments[4]->SetParent(pSegments[0]);

	//pSegments[4]->AddChild(pSegments[5]);
	//pSegments[5]->SetParent(pSegments[4]);

	//pSegments[3]->AddChild(pSegments[6]);
	//pSegments[6]->SetParent(pSegments[3]);

	//pSegments[5]->AddChild(pSegments[7]);
	//pSegments[7]->SetParent(pSegments[5]);

	//【case6】
	/*WireHarnessSegmentPointer pSegments[23];
	std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	pSegments[0]->SetAngle(0);
	pSegments[0]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	pSegments[1]->SetAngle(PI / 6);
	pSegments[1]->SetLength(200);

	std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	pSegments[2]->SetAngle(PI / 12);
	pSegments[2]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	pSegments[3]->SetAngle(5 * PI / 12);
	pSegments[3]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	pSegments[4]->SetAngle(-PI / 12);
	pSegments[4]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	pSegments[5]->SetAngle(-5 * PI / 12);
	pSegments[5]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p6(new CWireHarnessSegment); pSegments[6] = p6;
	pSegments[6]->SetAngle(-PI / 2);
	pSegments[6]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p7(new CWireHarnessSegment); pSegments[7] = p7;
	pSegments[7]->SetAngle(PI / 2);
	pSegments[7]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p8(new CWireHarnessSegment); pSegments[8] = p8;
	pSegments[8]->SetAngle(PI / 3);
	pSegments[8]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p9(new CWireHarnessSegment); pSegments[9] = p9;
	pSegments[9]->SetAngle(-PI / 4);
	pSegments[9]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p10(new CWireHarnessSegment); pSegments[10] = p10;
	pSegments[10]->SetAngle(PI / 4);
	pSegments[10]->SetLength(200);

	std::shared_ptr<CWireHarnessSegment> p11(new CWireHarnessSegment); pSegments[11] = p11;
	pSegments[11]->SetAngle(PI / 6);
	pSegments[11]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p12(new CWireHarnessSegment); pSegments[12] = p12;
	pSegments[12]->SetAngle(PI / 8);
	pSegments[12]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p13(new CWireHarnessSegment); pSegments[13] = p13;
	pSegments[13]->SetAngle(0);
	pSegments[13]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p14(new CWireHarnessSegment); pSegments[14] = p14;
	pSegments[14]->SetAngle(-PI / 8);
	pSegments[14]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p15(new CWireHarnessSegment); pSegments[15] = p15;
	pSegments[15]->SetAngle(-5 * PI / 6);
	pSegments[15]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p16(new CWireHarnessSegment); pSegments[16] = p16;
	pSegments[16]->SetAngle(PI / 3);
	pSegments[16]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p17(new CWireHarnessSegment); pSegments[17] = p17;
	pSegments[17]->SetAngle(PI / 4);
	pSegments[17]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p18(new CWireHarnessSegment); pSegments[18] = p18;
	pSegments[18]->SetAngle(-170 * PI / 180);
	pSegments[18]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p19(new CWireHarnessSegment); pSegments[19] = p19;
	pSegments[19]->SetAngle(10 * PI / 180);
	pSegments[19]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p20(new CWireHarnessSegment); pSegments[20] = p20;
	pSegments[20]->SetAngle(-PI / 3);
	pSegments[20]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p21(new CWireHarnessSegment); pSegments[21] = p21;
	pSegments[21]->SetAngle(-165 * PI / 180);
	pSegments[21]->SetLength(40);

	std::shared_ptr<CWireHarnessSegment> p22(new CWireHarnessSegment); pSegments[22] = p22;
	pSegments[22]->SetAngle(PI / 2 - PI / 180);
	pSegments[22]->SetLength(40);

	pSegments[0]->SetParent(NULL);
	pSegments[0]->AddChild(pSegments[1]);
	pSegments[1]->SetParent(pSegments[0]);

	pSegments[0]->AddChild(pSegments[10]);
	pSegments[10]->SetParent(pSegments[0]);

	pSegments[1]->AddChild(pSegments[2]);
	pSegments[2]->SetParent(pSegments[1]);

	pSegments[1]->AddChild(pSegments[3]);
	pSegments[3]->SetParent(pSegments[1]);

	pSegments[1]->AddChild(pSegments[4]);
	pSegments[4]->SetParent(pSegments[1]);

	pSegments[1]->AddChild(pSegments[5]);
	pSegments[5]->SetParent(pSegments[1]);

	pSegments[1]->AddChild(pSegments[6]);
	pSegments[6]->SetParent(pSegments[1]);

	pSegments[5]->AddChild(pSegments[7]);
	pSegments[7]->SetParent(pSegments[5]);

	pSegments[5]->AddChild(pSegments[8]);
	pSegments[8]->SetParent(pSegments[5]);

	pSegments[5]->AddChild(pSegments[9]);
	pSegments[9]->SetParent(pSegments[5]);

	pSegments[10]->AddChild(pSegments[11]);
	pSegments[11]->SetParent(pSegments[10]);

	pSegments[10]->AddChild(pSegments[12]);
	pSegments[12]->SetParent(pSegments[10]);

	pSegments[12]->AddChild(pSegments[13]);
	pSegments[13]->SetParent(pSegments[12]);

	pSegments[12]->AddChild(pSegments[14]);
	pSegments[14]->SetParent(pSegments[12]);

	pSegments[12]->AddChild(pSegments[15]);
	pSegments[15]->SetParent(pSegments[12]);

	pSegments[12]->AddChild(pSegments[16]);
	pSegments[16]->SetParent(pSegments[12]);

	pSegments[12]->AddChild(pSegments[17]);
	pSegments[17]->SetParent(pSegments[12]);

	pSegments[12]->AddChild(pSegments[18]);
	pSegments[18]->SetParent(pSegments[12]);

	pSegments[12]->AddChild(pSegments[19]);
	pSegments[19]->SetParent(pSegments[12]);

	pSegments[12]->AddChild(pSegments[20]);
	pSegments[20]->SetParent(pSegments[12]);

	pSegments[12]->AddChild(pSegments[21]);
	pSegments[21]->SetParent(pSegments[12]);

	pSegments[12]->AddChild(pSegments[22]);
	pSegments[22]->SetParent(pSegments[12]);*/


//【case7】
	//WireHarnessSegmentPointer pSegments[3];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(60);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//pSegments[1]->SetAngle(-PI / 200);
	//pSegments[1]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//pSegments[2]->SetAngle(PI / 18);
	//pSegments[2]->SetLength(50);



	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

//【case8】//矩形框案例cj-1
 //   Point2D Point1;
 //   Point1.m_x = 250;
	//Point1.m_y = 10;
	//Point2D Point2;
	//Point2.m_x = 100;
	//Point2.m_y = 0;
	//WireHarnessSegmentPointer pSegments[4];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//pSegments[1]->SetAngle(PI / 3);
	//pSegments[1]->SetLength(100);
	//pSegments[1]->m_bfrozen = true;

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//RectangleBox *Box2 = new RectangleBox(false, Point1, PI / 6, 20, 30);
	//p2->AddRectangleBox(Box2);
	//pSegments[2]->SetAngle(PI / 6);
	//pSegments[2]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	//RectangleBox *Box3 = new RectangleBox(false, Point2, 0, 20, 30);
	//p3->AddRectangleBox(Box3);
	//pSegments[3]->SetAngle(-PI / 3);
	//pSegments[3]->SetLength(59);


	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

	//pSegments[1]->AddChild(pSegments[3]);
	//pSegments[3]->SetParent(pSegments[1]);

//【case9】//矩形框案例cj-2
	//Point2D Point1;
	//Point1.m_x = 250;
	//Point1.m_y = 10;
	//Point2D Point2;
	//Point2.m_x = 100;
	//Point2.m_y = 30;
	//Point2D Point3;
	//Point3.m_x = 190;
	//Point3.m_y = 50;
	//WireHarnessSegmentPointer pSegments[4];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//pSegments[1]->SetAngle(PI / 3);
	//pSegments[1]->SetLength(100);
	//pSegments[1]->m_bfrozen = true;

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	////RectangleBox *Box2 = new RectangleBox(true, Point1,0, 20, 30);
	//RectangleBox *Box3 = new RectangleBox(true, Point3, 0, 50, 20);
	////p2->AddRectangleBox(Box2);
	//p2->AddRectangleBox(Box3);
	//pSegments[2]->SetAngle(PI / 6);
	//pSegments[2]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	//RectangleBox* Box4 = new RectangleBox(true, Point2, 0, 50, 20);
	//p3->AddRectangleBox(Box4);
	//pSegments[3]->SetAngle(-PI / 3);
	//pSegments[3]->SetLength(59);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

	//pSegments[1]->AddChild(pSegments[3]);
	//pSegments[3]->SetParent(pSegments[1]);

//【case10】//矩形框约束lrm-1：测试点矩形框和边矩形框是否按照预期保持与线束/x轴平行
	//Point2D Point1;
	//Point1.m_x = 100;
	//Point1.m_y = 20;
	//Point2D Point2;
	//Point2.m_x = 230;
	//Point2.m_y = 0;
	//WireHarnessSegmentPointer pSegments[3];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//pSegments[1]->SetAngle(0);
	//pSegments[1]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//RectangleBox* Box2 = new RectangleBox(true, Point1, 0, 50, 20);
	//RectangleBox* Box3 = new RectangleBox(false, Point2, 0, 50, 20);
	//p2->AddRectangleBox(Box2);	
	//p2->AddRectangleBox(Box3);
	//pSegments[2]->SetAngle(PI / 6);
	//pSegments[2]->SetLength(200);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

//【case11】//矩形框约束lrm-2：矩形框1与矩形框2交叉
	//WireHarnessSegmentPointer pSegments[3];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//Point2D Point1_1(100, -20); RectangleBox* Box1_1 = new RectangleBox(true, Point1_1, 0, 50, 20); p1->AddRectangleBox(Box1_1);
	//Point2D Point1_2(230, 0); RectangleBox* Box1_2 = new RectangleBox(false, Point1_2, 0, 50, 20); p1->AddRectangleBox(Box1_2);
	//pSegments[1]->SetAngle(55*PI / 180);
	//pSegments[1]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//Point2D Point2_1(100, 20); RectangleBox* Box2_1 = new RectangleBox(true, Point2_1, 0, 50, 20); p2->AddRectangleBox(Box2_1);
	//Point2D Point2_2(230, 0); RectangleBox* Box2_2 = new RectangleBox(false, Point2_2, 0, 50, 20); p2->AddRectangleBox(Box2_2);
	//pSegments[2]->SetAngle(PI / 6);
	//pSegments[2]->SetLength(200);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

//【case12】//矩形框约束lrm-3：矩形框1与矩形框2交叉
	//WireHarnessSegmentPointer pSegments[3];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//Point2D Point1_1(100, -20); RectangleBox* Box1_1 = new RectangleBox(true, Point1_1, 0, 50, 20); p1->AddRectangleBox(Box1_1);
	//Point2D Point1_2(230, 0); RectangleBox* Box1_2 = new RectangleBox(false, Point1_2, 0, 50, 20); p1->AddRectangleBox(Box1_2);
	//pSegments[1]->SetAngle(35 * PI / 180);
	//pSegments[1]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//Point2D Point2_1(21, -20); RectangleBox* Box2_1 = new RectangleBox(true, Point2_1, 0, 50, 20); 
	//p2->AddRectangleBox(Box2_1);
	//Point2D Point2_2(59, -20); RectangleBox* Box2_2 = new RectangleBox(true, Point2_2, 0, 50, 20);
	//p2->AddRectangleBox(Box2_2);
	//Point2D Point2_3(23, 20); RectangleBox* Box2_3 = new RectangleBox(true, Point2_3, 0, 50, 20);
	//p2->AddRectangleBox(Box2_3);
	//Point2D Point2_4(53, -20); RectangleBox* Box2_4 = new RectangleBox(true, Point2_4, 0, 50, 20);
	//p2->AddRectangleBox(Box2_4);
	//pSegments[2]->SetAngle(PI / 6);
	//pSegments[2]->SetLength(200);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

//【case13】//矩形框约束lrm-4：矩形框1与矩形框2交叉
	/*WireHarnessSegmentPointer pSegments[4];
	std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	pSegments[0]->SetAngle(0);
	pSegments[0]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	Point2D Point1_1(100, -20); RectangleBox* Box1_1 = new RectangleBox(true, Point1_1, 0, 50, 20); p1->AddRectangleBox(Box1_1);
	Point2D Point1_2(230, 0); RectangleBox* Box1_2 = new RectangleBox(false, Point1_2, 0, 50, 20); p1->AddRectangleBox(Box1_2);
	pSegments[1]->SetAngle(30 * PI / 180);
	pSegments[1]->SetLength(200);

	std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	Point2D Point2_1(100, 20); RectangleBox* Box2_1 = new RectangleBox(true, Point2_1, 0, 50, 20); p2->AddRectangleBox(Box2_1);
	pSegments[2]->SetAngle(0 * PI / 180);
	pSegments[2]->SetLength(400);
	pSegments[2]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	Point2D Point3_1(100, 20); RectangleBox* Box3_1 = new RectangleBox(true, Point3_1, 0, 50, 20); p3->AddRectangleBox(Box3_1);
	Point2D Point3_2(230, 0); RectangleBox* Box3_2 = new RectangleBox(false, Point3_2, 0, 50, 20); p3->AddRectangleBox(Box3_2);
	pSegments[3]->SetAngle(155 * PI / 180);
	pSegments[3]->SetLength(200);

	pSegments[0]->SetParent(NULL);
	pSegments[0]->AddChild(pSegments[1]);
	pSegments[1]->SetParent(pSegments[0]);

	pSegments[0]->AddChild(pSegments[2]);
	pSegments[2]->SetParent(pSegments[0]);

	pSegments[2]->AddChild(pSegments[3]);
	pSegments[3]->SetParent(pSegments[2]);*/

//【case14】//矩形框约束lrm-5：矩形框1与线束2交叉
	//WireHarnessSegmentPointer pSegments[2];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0*PI/180);
	//pSegments[0]->SetLength(300);
	//pSegments[0]->m_bfrozen = true;

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//Point2D Point1_2(100, 20); RectangleBox* Box1_2 = new RectangleBox(true, Point1_2, 0, 50, 20); p1->AddRectangleBox(Box1_2);
	//pSegments[1]->SetAngle(170 * PI / 180);
	//pSegments[1]->SetLength(200);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

//【case15】//矩形框约束lrm-6：多矩形框交叉问题
	//WireHarnessSegmentPointer pSegments[6];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//Point2D Point1_2(230, 0); RectangleBox* Box1_2 = new RectangleBox(false, Point1_2, 0, 50, 20); p1->AddRectangleBox(Box1_2);
	//pSegments[1]->SetAngle(30 * PI / 180);
	//pSegments[1]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//Point2D Point2_1(100, 20); RectangleBox* Box2_1 = new RectangleBox(true, Point2_1, 0, 50, 20); p2->AddRectangleBox(Box2_1);
	//pSegments[2]->SetAngle(0 * PI / 180);
	//pSegments[2]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	//Point2D Point3_1(100, 20); RectangleBox* Box3_1 = new RectangleBox(true, Point3_1, 0, 50, 20); p3->AddRectangleBox(Box3_1);
	//Point2D Point3_2(120, 0); RectangleBox* Box3_2 = new RectangleBox(false, Point3_2, 0, 50, 20); p3->AddRectangleBox(Box3_2);
	//pSegments[3]->SetAngle(90 * PI / 180);
	//pSegments[3]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	//Point2D Point4_1(100, 20); RectangleBox* Box4_1 = new RectangleBox(true, Point4_1, 0, 50, 20); p4->AddRectangleBox(Box4_1);
	//pSegments[4]->SetAngle(0 * PI / 180);
	//pSegments[4]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	//Point2D Point5_1(100, 20); RectangleBox* Box5_1 = new RectangleBox(true, Point5_1, 0, 50, 20); p5->AddRectangleBox(Box5_1);
	//Point2D Point5_2(230, 0); RectangleBox* Box5_2 = new RectangleBox(false, Point5_2, 0, 50, 20); p5->AddRectangleBox(Box5_2);
	//pSegments[5]->SetAngle(155 * PI / 180);
	//pSegments[5]->SetLength(200);


	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

	//pSegments[2]->AddChild(pSegments[3]);
	//pSegments[3]->SetParent(pSegments[2]);

	//pSegments[2]->AddChild(pSegments[4]);
	//pSegments[4]->SetParent(pSegments[2]);

	//pSegments[4]->AddChild(pSegments[5]);
	//pSegments[5]->SetParent(pSegments[4]);



//【case16】//矩形框约束lrm-7：矩形框1与线束2交叉
	//WireHarnessSegmentPointer pSegments[4];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//Point2D Point1_2(50, 25); RectangleBox* Box1_2 = new RectangleBox(true, Point1_2, 0, 50, 20); p1->AddRectangleBox(Box1_2);
	//pSegments[1]->SetAngle(30 * PI / 180);
	//pSegments[1]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//pSegments[2]->SetAngle(0 * PI / 180);
	//pSegments[2]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	//Point2D Point3_2(50, 25); RectangleBox* Box3_2 = new RectangleBox(true, Point3_2, 0, 50, 20); p3->AddRectangleBox(Box3_2);
	//pSegments[3]->SetAngle(90 * PI / 180);
	//pSegments[3]->SetLength(100);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

	//pSegments[2]->AddChild(pSegments[3]);
	//pSegments[3]->SetParent(pSegments[2]);

//【case17】//矩形框约束lrm-8：不同种类矩形框交叉
	//WireHarnessSegmentPointer pSegments[4];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//Point2D Point1_1(200, -20); RectangleBox* Box1_1 = new RectangleBox(true, Point1_1, 0, 50, 20); p1->AddRectangleBox(Box1_1);
	//Point2D Point1_2(430, 0); RectangleBox* Box1_2 = new RectangleBox(false, Point1_2, 0, 50, 20); p1->AddRectangleBox(Box1_2);
	//pSegments[1]->SetAngle(30 * PI / 180);
	//pSegments[1]->SetLength(400);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//Point2D Point2_1(275, 20); RectangleBox* Box2_1 = new RectangleBox(true, Point2_1, 0, 50, 20); p2->AddRectangleBox(Box2_1);
	//pSegments[2]->SetAngle(0 * PI / 180);
	//pSegments[2]->SetLength(400);
	//pSegments[2]->m_bfrozen = true;

	//std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	//Point2D Point3_1(100, 20); RectangleBox* Box3_1 = new RectangleBox(true, Point3_1, 0, 50, 20); p3->AddRectangleBox(Box3_1);
	//Point2D Point3_2(230, 0); RectangleBox* Box3_2 = new RectangleBox(false, Point3_2, 0, 50, 20); p3->AddRectangleBox(Box3_2);
	//pSegments[3]->SetAngle(155 * PI / 180);
	//pSegments[3]->SetLength(200);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);

	//pSegments[2]->AddChild(pSegments[3]);
	//pSegments[3]->SetParent(pSegments[2]);

//【case18】//矩形框约束lrm-9：矩形框1与矩形框2交叉(与主干交叉)
	//WireHarnessSegmentPointer pSegments[3];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);
	//pSegments[0]->m_bfrozen = true;

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//Point2D Point1_1(100, 20); RectangleBox* Box1_1 = new RectangleBox(true, Point1_1, 0, 50, 20); p1->AddRectangleBox(Box1_1);
	//Point2D Point1_2(230, 0); RectangleBox* Box1_2 = new RectangleBox(false, Point1_2, 0, 50, 20); p1->AddRectangleBox(Box1_2);
	//pSegments[1]->SetAngle(165 * PI / 180);
	//pSegments[1]->SetLength(200);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//Point2D Point2_1(100, -20); RectangleBox* Box2_1 = new RectangleBox(true, Point2_1, 0, 50, 20); p2->AddRectangleBox(Box2_1);
	//Point2D Point2_2(230, 0); RectangleBox* Box2_2 = new RectangleBox(false, Point2_2, 0, 50, 20); p2->AddRectangleBox(Box2_2);
	//pSegments[2]->SetAngle(-165 * PI / 180);
	//pSegments[2]->SetLength(200);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);


//【case19】//矩形框约束lrm-10：矩形框1与矩形框2交叉
	//WireHarnessSegmentPointer pSegments[3];
	//std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	//pSegments[0]->SetAngle(0);
	//pSegments[0]->SetLength(100);
	//pSegments[0]->m_bfrozen = true;

	//std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	//Point2D Point1_1(200, 20); RectangleBox* Box1_1 = new RectangleBox(true, Point1_1, 0, 50, 20); p1->AddRectangleBox(Box1_1);
	//Point2D Point1_2(330, 0); RectangleBox* Box1_2 = new RectangleBox(false, Point1_2, 0, 50, 20); p1->AddRectangleBox(Box1_2);
	//pSegments[1]->SetAngle(170 * PI / 180);
	//pSegments[1]->SetLength(300);

	//std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	//Point2D Point2_1(200, -20); RectangleBox* Box2_1 = new RectangleBox(true, Point2_1, 0, 50, 20); p2->AddRectangleBox(Box2_1);
	//Point2D Point2_2(330, 0); RectangleBox* Box2_2 = new RectangleBox(false, Point2_2, 0, 50, 20); p2->AddRectangleBox(Box2_2);
	//pSegments[2]->SetAngle(-175 * PI / 180);
	//pSegments[2]->SetLength(300);

	//pSegments[0]->SetParent(NULL);
	//pSegments[0]->AddChild(pSegments[1]);
	//pSegments[1]->SetParent(pSegments[0]);

	//pSegments[0]->AddChild(pSegments[2]);
	//pSegments[2]->SetParent(pSegments[0]);


	/*WireHarnessSegmentPointer pSegments[4];
	std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	pSegments[0]->SetAngle(0);
	pSegments[0]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	Point2D Point1_2(50, 25); RectangleBox* Box1_2 = new RectangleBox(true, Point1_2, 0, 50, 20); p1->AddRectangleBox(Box1_2);
	pSegments[1]->SetAngle(30 * PI / 180);
	pSegments[1]->SetLength(200);

	std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	pSegments[2]->SetAngle(0 * PI / 180);
	pSegments[2]->SetLength(200);

	std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	Point2D Point3_2(50, 25); RectangleBox* Box3_2 = new RectangleBox(true, Point3_2, 0, 50, 20); p3->AddRectangleBox(Box3_2);
	pSegments[3]->SetAngle(90 * PI / 180);
	pSegments[3]->SetLength(100);

	pSegments[0]->SetParent(NULL);
	pSegments[0]->AddChild(pSegments[1]);
	pSegments[1]->SetParent(pSegments[0]);

	pSegments[0]->AddChild(pSegments[2]);
	pSegments[2]->SetParent(pSegments[0]);

	pSegments[2]->AddChild(pSegments[3]);
	pSegments[3]->SetParent(pSegments[2]);

	*/
	CLayoutManagement layout;
	layout.SetSegmentTree(pSegments[0]);


	//=====before perform===== 
	printf("Before performing layout.........................\n");
	initgraph(2000, 840, SHOWCONSOLE);
	setorigin(300, 500);
	setaspectratio(1, -1);
	cout << "After initialization, show the initial result:" << endl;
	EasyXLinePaint(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	char pause = getchar();

	//=====NegativePlatePerforming=====
	printf("NegativePlatePerform layout.............................\n");
	WireHarnessSegmentPointer Root = pSegments[0];
	CNegativePlateLayoutManagement negativeplatelayout;
	negativeplatelayout.NegativePlateLayout(Root);//负线板布局

	printf("After NegativePlatePerform, show the result.............................\n");
	EasyXLinePaint(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	pause = getchar();

	//=====Performing=====
	printf("Perform layout.............................\n");
	layout.PerformSGD();
	layout.InsertRectangleBoxAll();
	char pause3; cin >> pause3;

	//第八步，展示最终结果
	layout.MarkAccordingToBreakingConstraint();//标记
	EasyXLinePaint(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	printf("After perform layout, show the best result.......................\n");
	char last_pause; cin >> last_pause;
	_getch();
	closegraph();
	//=====after perform=====
	printf("After performing layout.........................\n");

	cout << "waiting for the graphshow........................." << endl;
	char final_pause; cin >> final_pause;//暂停查看最终结果
	_getch();
	closegraph();


}


void test005()
{
	WireHarnessSegmentPointer pSegments[6];

	std::shared_ptr<CWireHarnessSegment> p0(new CWireHarnessSegment); pSegments[0] = p0;
	pSegments[0]->SetAngle(0);
	pSegments[0]->SetLength(100);
	//pSegments[0]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p1(new CWireHarnessSegment); pSegments[1] = p1;
	pSegments[1]->SetAngle(0);
	pSegments[1]->SetLength(100);
	//pSegments[1]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p2(new CWireHarnessSegment); pSegments[2] = p2;
	pSegments[2]->SetAngle(0);
	pSegments[2]->SetLength(100);
	//pSegments[2]->m_bfrozen = true;

	std::shared_ptr<CWireHarnessSegment> p3(new CWireHarnessSegment); pSegments[3] = p3;
	pSegments[3]->SetAngle(0);
	pSegments[3]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p4(new CWireHarnessSegment); pSegments[4] = p4;
	pSegments[4]->SetAngle(0);
	pSegments[4]->SetLength(100);

	std::shared_ptr<CWireHarnessSegment> p5(new CWireHarnessSegment); pSegments[5] = p5;
	pSegments[5]->SetAngle(0);
	pSegments[5]->SetLength(100);

	
	pSegments[0]->SetParent(NULL);
	pSegments[0]->AddChild(pSegments[1]);
	pSegments[1]->SetParent(pSegments[0]);

	pSegments[1]->AddChild(pSegments[2]);
	pSegments[2]->SetParent(pSegments[1]);

	pSegments[2]->AddChild(pSegments[3]);
	pSegments[3]->SetParent(pSegments[2]);

	pSegments[3]->AddChild(pSegments[4]);
	pSegments[4]->SetParent(pSegments[3]);

	pSegments[4]->AddChild(pSegments[5]);
	pSegments[5]->SetParent(pSegments[4]);


	CLayoutManagement layout;
	layout.SetSegmentTree(pSegments[0]);

	//=====before perform===== 
	printf("Before performing layout.........................\n");
	initgraph(2000, 800, SHOWCONSOLE);
	setorigin(300, 500);
	setaspectratio(1.5, 1.5);

	cout << "After initialization, show the initial result:" << endl;
	EasyXLinePaint(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	//ShowHarnessSegmentTree(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	char pause = getchar();

	//=====NegativePlatePerforming=====
	printf("NegativePlatePerform layout.............................\n");
	WireHarnessSegmentPointer Root = pSegments[0];
	CNegativePlateLayoutManagement negativeplatelayout;
	negativeplatelayout.NegativePlateLayout(Root);//负线板布局
	layout.MarkAccordingToBreakingConstraint();
	printf("After NegativePlatePerform, show the result.............................\n");
	EasyXLinePaint(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	//ShowHarnessSegmentTree(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
	pause = getchar();
	cleardevice();
	EasyXLinePaint(pSegments, sizeof(pSegments) / sizeof(pSegments[0]));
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