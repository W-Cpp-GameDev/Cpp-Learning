#include"woker_Manager.h"
WokerManager::WokerManager()
{

}
WokerManager::~WokerManager()
{

}
//菜单展示
void WokerManager::ShowMenu()
{
	cout << "********** 欢迎使用职工管理系统！***********" << endl;
	cout << "************** 0.退出管理系统 **************" << endl;
	cout << "************** 1.增加职工信息 **************" << endl;
	cout << "************** 2.显示职工信息 **************" << endl;
	cout << "************** 3.删除职工信息 **************" << endl;
	cout << "************** 4.修改职工信息 **************" << endl;
	cout << "************** 5.查找职工信息 **************" << endl;
	cout << "************** 6.按照编号排序 **************" << endl;
	cout << "************** 7.清空职工信息 **************" << endl;
	cout << "********************************************" << endl;
}
//退出函数
void WokerManager::ExitSystem()
{
	cout << "欢迎下次使用" << endl;
	system("pause");
	exit(0);
}