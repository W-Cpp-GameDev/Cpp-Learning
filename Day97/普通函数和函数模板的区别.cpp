#include<iostream>
using namespace std;
//普通函数和函数模板的区别
//
//1.普通函数调用可以发生隐式类型转换
//2.函数模板 用自动类型推导, 不可以发生隐式类型转换
//3.函数模板 用显示指定类型, 可以发生隐式类型转换

//普通函数
int myadd(int a, int b)
{
	return a + b;
}
void test()
{
	int a = 10;
	int b = 20;
	char c = 'a';//"a" ASCLL码 为 97
	cout << myadd(a, b) << endl;
	cout << myadd(a, c) << endl;
}
//函数模板
template<class T>
T myAdd(T a, T b)
{
	return a + b;
}
void test01()
{
	int a = 10;
	char b = 'b';//"b" ASCLL码 为 98
	//自动类型推导
	//cout << myAdd(a, b);报错
	//显式指定类型
	cout << myAdd<int>(a,b) << endl;
}
int main()
{
	test();
	test01();
	string s = "sport_ai_2026";

	cout << s.size() << " " << s.substr(6, 2) << endl;
	return 0;
}