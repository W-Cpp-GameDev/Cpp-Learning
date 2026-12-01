#include<iostream>
using namespace std;
class Base1
{
public:
	Base1()
	{
		M_a = 20;
		M_b = 2;
	}
	int M_a;
	int M_b;
};
class Base2
{
public:
	Base2()
	{
		M_b = 60;
	}
	int M_b;
};
class Son :public Base1, public Base2
{
public:
	Son()
	{
		M_c = 100;
		m_d = 67;
	}
	int M_c;
	int m_d;
};
//子类 要继承Base1  Base2
//语法 class 子类 ： 继承方式 父类1，继承方式 父类2  ..... 
void test()
{
	cout << "sizeof (Son) = " << sizeof(Son) << endl;
	Son s;
	cout << s.M_a;
	//当父类中出现同名成员，需要加作用域区分
	//当父类中出现同名成员，需要加作用域区分
	cout << "Base1 M_b = " << s.Base1::M_b << endl;
	cout << "Base2 M_b = " << s.Base2::M_b << endl;
}
int main()

{
	test();
	return 0;
}