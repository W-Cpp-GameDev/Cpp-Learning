#include<iostream>
using namespace std;
class Base
{
public:
	Base()
	{
		M_a = 100;
	}
	void func()
	{
		cout << "Base 下的 func " << endl;
	}
	void func(int a)
	{
		cout << "Base 下 func(int a) " << endl;
	}
	int M_a = 0;

};
class Son :public Base
{
public:
	Son()
	{
		M_a = 200;
	}
	void func()
	{
		cout << "Son 下的 func " << endl;
	}
	int M_a = 0;
};
void test01()
{
	Son S;
	cout << "Son  下 M_a = " << S.M_a<<endl;
	//如果通过子类对象  访问到父类中同名成员，需要加作用域
	cout << "Base 下 M_a = " << S.Base::M_a << endl;
	S.func();
	S.Base::func();
	cout << "------------------" << endl;
	//如果子类中出现和父类同名的成员函数，子类的同名成员会隐藏掉父类中所有同名成员函数
	// 如果想访问到父类中被隐藏的同名成员函数，需要加作用域
	//S.func(188);报错
	S.Base::func(188);
}
int main()
{
	test01();
	return 0;
}