#include<iostream>
using namespace std;
#include"woker_Manager.h"
#include"woker.h"
#include"employee.h"
#include"Boss.h"
#include"manager.h"
int main()
{
	//Woker* woker = NULL;
	//woker = new Employee(1, "高斯", 1);
	//woker->ShowInfo();
	//delete woker;
	//woker = new Manager(2, "张良", 2);
	//woker->ShowInfo();
	//delete woker;
	//woker = new Boss(3, "宫本武藏", 3);
	//woker->ShowInfo();
	//delete woker;
	WokerManager wm;
	int choice = 0;//保存用户选择
	while (true)
	{
		wm.ShowMenu();
		cout << "请输入您的选项" << endl;
		cin >> choice;//接受用户选择
		switch (choice)
		{
		case 0://退出系统
			wm.ExitSystem();
			break;
		case 1://增加职工
			wm.Addnum();
			system("pause");
			system("cls");
			break;
		case 2://显示职工
			wm.Show_Emp();
			break;
		case 3://删除职工
			wm.Del_Emp();
			break;
		case 4://修改职工
			wm.Mod_Emp();
			break;
		case 5://查找职工
			wm.Find();
			break;
		case 6://排序职工
			wm.Sort_Emp();
			break;
		case 7://清空文档
			wm.clean_file();
			break;
		default:
			system("cls");
			break;
		}
	}
	return 0;
}