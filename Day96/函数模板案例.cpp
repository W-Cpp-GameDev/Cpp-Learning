#include<iostream>
using namespace std;
//实现通用 对数组进行排序的函数
//规则 从大到小
//算法 选择
//测试 char 数组 int 数组
// 交换函数模板
 template<class T>
 void myswap(T&a,T&b)
 {
	 T temp = a;
	 a = b;
	 b = temp;
 }
template<class T>
//排序算法
void mysort(T s[], int len)
{
	for (int i = 0;i < len;i++)
	{
		int max = i;//认定的最大值下标
		for (int j = i + 1;j < len;j++)
		{
			
			if (s[j] > s[max])
			{
				max = j;

			}
		}
		if (max != i)
		{
			myswap(s[i], s[max]);
		}
	}
}
//打印模板
template<class T>
void print(T s[], int len)
{
	for (int i = 0;i < len;i++)
	{
		cout << s[i];
	}
}
void test01()
{
	//测试 char 模板
	char chararr[] = "bdcefa";
	int len = sizeof(chararr) / sizeof(chararr[0]) - 1;
	mysort(chararr, len);
	print(chararr, len);
}
void test02()
{
	//测试 int 模板
	int s[] = { 1,3,2,5,6,7,8,9 };
	int len = sizeof(s) / sizeof(s[0]);
	mysort(s, len);
	print(s, len);
}
int main()
{
	test01();
	cout << endl;
	test02();
	return 0;
}