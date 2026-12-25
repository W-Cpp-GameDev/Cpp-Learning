#pragma once//防止头文件重复包含
#include<iostream>//包含输入输出流的头文件
using namespace std;//使用标准命名空间
#include"woker.h"
#include"Boss.h"
#include"employee.h"
#include"manager.h"
#include<fstream>
#include<vector>
#define FILENAME "emFile.txt"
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
	//记录当前人数
	int m_EmpNum;
	//职工数组
	Woker** m_EmpArry;
	//添加职工
	void Addnum();
	//保存文件
	void save();
	//判断文件是否为空
	bool m_FileEmp;
	//统计职工人数
	int getEmpNum();
	//初始化员工
	void init_Emp();
	//显示员工
	void Show_Emp();
	//删除职工
	void Del_Emp();
	//判断职工是否存在,存在返回职工在数组中的位置,不存在返回-1
	int isExist(int id);
	//修改职工
	void Mod_Emp();
	///查找职工
	void Find();
	//按编号排序
	void Sort_Emp();
	//清空文件
	void clean_file();
};