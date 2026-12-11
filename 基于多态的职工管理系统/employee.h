#pragma once
#include<iostream>
using namespace std;
#include"woker.h"
class Employee:public Woker
{
	
public:
	Employee(int id, string name, int Deptid);
	//显示个人信息
	virtual void ShowInfo();
	//获取岗位名称
	virtual string getDeptId();
};
