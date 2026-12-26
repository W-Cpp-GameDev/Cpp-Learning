#include<iostream>
using namespace std;
template<typename T>
void swap1(T& a, T& b)
{
	T temp = a;
	a = b;
	b = temp;
}
int main()
{
	int a = 10;
	int b = 20;
	//1.自动类型推导
	//swap1(a, b);
	//2.显示指定类型
	swap1<int>(a, b);
	cout << "a = " << a << endl;
	cout << "b = " << b << endl;
	return 0;
}