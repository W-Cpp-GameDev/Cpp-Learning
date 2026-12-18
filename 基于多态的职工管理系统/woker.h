#pragma once
#include<iostream>
using namespace std;
#include<string>

class Woker
{
public:
	virtual ~Woker() = default;

	//显示个人信息
	virtual void ShowInfo() = 0;
	//获取岗位名称
	virtual string getDeptId() = 0;
	//职工编号
	int m_Id = 0;
	// 职工姓名
	string m_name;
	// 部门编号
	int m_DeptId = 0;
	
	
};