#include <iostream>
#include <stdio.h>
#include <memory>
#include "LayoutManagement.h"
#include "test/test.h"
using namespace std;
int main(int argc, char* argv[])
{
	//test001();
	//test002();
	//test003();
	//test004();
	//test005();
	//jsontest();
	//在main函数中启动服务器
	int flag = 2;
	CLayoutManagement layoutManager;
	//========================训练RL模型========================
	if (flag == 1)
	{
		layoutManager.StartSocketServer(8888);
		// 保持程序运行
		std::cout << "按任意键停止服务器..." << std::endl;
		std::cin.get();
		layoutManager.StopSocketServer();
	}
	//========================使用RL模型========================
	if (flag == 2)
	{
		layoutManager.SocketWithRL();
	}
	if (flag == 3)
	{
		layTest();
		//jsontest();
		//test004();
	}
	
	return 0;
}
