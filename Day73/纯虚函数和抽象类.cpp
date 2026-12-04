#include<iostream>
using namespace std;
class Base
{
public:
	//纯虚函数
	//只要有一个纯虚函数,这个类就叫抽象类
	//抽象类特点
	//1.无法实例化对象
	//2.抽象类的子类 必须重写父类中的纯虚函数 否则也属于抽象类
	virtual void func() = 0;
};
class Son :public Base
{
public:
	
	virtual void func()
	{
		cout << "Son - func " << endl;
	}
};
void test()
{
	//Base B;//抽象类无法实例化对象
	//new Base;
	Base* B = new Son;
	B->func();
}
int main()
{
	test();
	return 0;
}