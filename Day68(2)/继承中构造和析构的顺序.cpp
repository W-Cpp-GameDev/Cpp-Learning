#include<iostream>
using namespace std;
class Base
{
public:
	Base()
	{
		cout << "Base 的构造函数" << endl;

	}
	~Base()
	{
		cout << "Base 的析构函数" << endl;
	}
};
class Son :public Base
{
public:
	Son()
	{
		cout << "Son 的构造函数" << endl;

	}
	~Son()
	{
		cout << "Son 的析构函数" << endl;
	}
};
//继承中的构造和析构顺序：
//先构造父类，在构造子类，析构的顺序与构造的顺序相反
void test()
{
	//Base B;
	Son S;
}
int main()
{
	test();
	return 0;
}