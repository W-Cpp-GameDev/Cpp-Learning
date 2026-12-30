#include<iostream>
using namespace std;
// 普通函数与函数模板调用规则

//1. 如果函数模板与普通函数都可以调用 优先调用普通函数
//2. 可以通过空模板参数列表 强制调用函数模板 
//3, 函数模板可以发生函数重载
//4. 如果函数模板可以产生更好的匹配, 优先调用函数模板

void myprint(int a, int b)
{
	cout << "调用普通函数" << endl;
}
template<class T>
void myprint(T a, T b)
{
	cout << "调用模板" << endl;
}
template<class T>
void myprint(T a, T b,T c)
{
	cout << "调用重载后的模板" << endl;
}
void test()
{
	int a = 0;
	int b = 0;
	myprint(a, b);

	//利用空模板强制调用函数模板
	myprint<>(a, b);
	myprint(a, b, 2);
	//
	char s = 'a';
	char g = ' b';
	myprint(s, g);//直接推导出 T 为char 类型 调用模板,没有将char 转换为int 类型

}
int main()
{
	test();
	return 0;
}