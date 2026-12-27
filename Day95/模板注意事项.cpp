#include<iostream>
using namespace std;
//1.自动类型推导,必须推导出一致的数据类型才可以继续
template<typename T>
void myswap(T& a, T& b)
{
	T temp = a;
	a = b;
	b = temp;
}
void test1()
{
	int a = 10;
	int b = 20;
	myswap(a, b);
	cout << "a = " << a << endl;
	cout << "b = " << b << endl;
	char c = 'c';
	//myswap(a, c);报错
}
//2.模板必须要确定出T的类型才可以继续使用
template<class T>
void func()
{
	cout << "func-调用" << endl;
}
void test2()
{
	//func();无法使用
	func<int>();
}
int main()
{
	test1();
	test2();
	return 0;
}