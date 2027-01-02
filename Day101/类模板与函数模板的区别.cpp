#include<iostream>
using namespace std;
#include<string>
//类模板与函数模板的区别
template<class Nametpe,class Agetype = int>
class Person
{
public:
	Person(Nametpe name, Agetype age)
	{
		this->name = name;
		this->age = age;
	}
	Nametpe name;
	Agetype age;
	void showPerson()
	{
		cout << "姓名：" << this->name << " 年龄：" << this->age << endl;
	}
};
//1. C++17以前,类模板没有自动类型推导方式
void test01()
{
	Person p("唐三", 13);//C++17 起，符合条件时可以通过 CTAD 推导。
	p.showPerson();
	cout << "_________________" << endl;
	Person<string, int> p1("擎天柱", 1000);//显式指定类型
	p1.showPerson();
}
//2. 类模板在模板参数列表中可以有默认参数
void test02()
{
	Person<string> p2("佐菲", 1000);//类模板在模板参数列表中可以有默认参数
	p2.showPerson();
}
int main()
{
	test01();
	test02();
	return 0;
}