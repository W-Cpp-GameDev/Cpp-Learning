#include<iostream>
using namespace std;
#include<string>
//模板的局限性
//模板并不是万能的 有些特定的数据类型 需要用具体化方式做特殊实现
//自定义类型
class person
{
public:
	person(int a, string b)
	{
		this->age = a;
		this->name = b;
	}
	int age;
	string name;
};
//对比两个数据是否相等函数
template<class T>
bool mycompare(T& a, T& b)
{
	if (a == b)
	{
		
		return true;
	}
	else
	{
		return false;
	}
}
template<>bool mycompare(person& a, person& b)
{
	if (a.age == b.age && a.name == b.name)
	{
		return true;
	}
	else
	{
		return false;
	}
}
int main()
{
	int a = 19;
	int b = 3;
	if (mycompare(a, b))
	{
		cout << "a = b" << endl;
	}
	else
	{
		cout << "a != b" << endl;
	}
	person p1(2, "u");
	person p2(2, "u");
	bool ret = mycompare(p1, p2); // 语法没问题  但报错了,加上 
	if (ret)
	{
		cout << "p1 = p2" << endl;
	}
	else
	{
		cout << "p1 != p2" << endl;
	}
	return 0; 
}