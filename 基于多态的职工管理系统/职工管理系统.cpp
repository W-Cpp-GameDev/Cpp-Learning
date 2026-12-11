#include<iostream>
using namespace std;
#include"woker_Manager.h"
#include"woker.h"
#include"employee.h"
int main()
{
	Woker* woker = NULL;
	woker = new Employee(1, "高斯", 1);
	woker->ShowInfo();
	//WokerManager wm;
	//int choice = 0;//保存用户选择
	//while (true)
	//{
	//	wm.ShowMenu();
	//	cout << "请输入您的选项" << endl;
	//	cin >> choice;//接受用户选择
	//	switch (choice)
	//	{
	//	case 0://退出系统
	//		wm.ExitSystem();
	//		break;
	//	case 1://增加职工
	//		break;
	//	case 2://显示职工
	//		break;
	//	case 3://删除职工
	//		break;
	//	case 4://修改职工
	//		break;
	//	case 5://查找职工
	//		break;
	//	case 6://排序职工
	//		break;
	//	case 7://清空文档
	//		break;
	//	default:
	//		system("cls");
	//		break;
	//	}
	//}
	return 0;
}