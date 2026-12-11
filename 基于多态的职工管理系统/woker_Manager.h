#pragma once//防止头文件重复包含
#include<iostream>//包含输入输出流的头文件
using namespace std;//使用标准命名空间
class WokerManager
{
public:
	//构造函数
	WokerManager();

	//菜单展示
	void ShowMenu();
	//析构函数
	~WokerManager();
	//退出函数
	void ExitSystem();
};