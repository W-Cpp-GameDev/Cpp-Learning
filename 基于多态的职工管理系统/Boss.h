#pragma once
#include<iostream>
using namespace std;
#include"woker.h"
//老板类
class Boss :public Woker
{
public:
	Boss(int id, string name, int Did);
	//显示个人信息
	virtual void ShowInfo();
	//获取岗位名称
	virtual string getDeptId();


};

