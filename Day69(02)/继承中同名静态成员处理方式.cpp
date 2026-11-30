#include<iostream>
using namespace std;
class Base
{
public:
	static int M_a;
	static void func()
	{
		cout << "Base - func " << endl;
	}
	static void func(int a)
	{
		cout << "Base - func(int a) " << endl;
	}

};
int Base::M_a = 100;//类内声明类外初始化
class Son:public Base
{
public:
	static int M_a;
	static void func()
	{
		cout << "Son - func " << endl;
	}

};
int Son::M_a = 200;
//同名静态成员
void test()
{
	Son s;
    //通过对象来访问
	cout << "Son - M_a = " << s.M_a << endl;
	cout << "Base - M_a = " << s.Base::M_a << endl;
	//通过类名来访问
	cout << "Son - M_a = " << Son::M_a << endl;
	cout << "Base - M_a = " << Son::Base::M_a << endl;

}
//同名静态成员函数
void test02()
{
	Son s;
	//通过对象来访问
	s.func();
	s.Base::func();
	cout << "------------------" << endl;
	//通过类名来访问
	Son::func();
	Son::Base::func();
	cout << "------------------" << endl;
	//子类出现和父类同名静态成员函数，也会隐藏父类中所有同名成员函数
	// 如果想访问父类中被隐藏同名成员，需要加作用域
	//s.func(199);不可以访问，被隐藏了，要加作用域
	//通过对象来访问
	s.Base::func(10);
	//通过类名来访问
	Son::Base::func(99);
}
int main()
{
	test();
	cout << "------------------" << endl;
	test02();
	return 0;
}