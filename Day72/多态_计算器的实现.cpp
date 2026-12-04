#include<iostream>
using namespace std;
#include<string>
//普通实现
class Caculator
{
public:
	int getret(string oper)
	{
		if(oper == "+")
		{
			return M_a + M_b;
		}
		else if(oper == "-")
		{
			return M_a - M_b;
		}
		else if(oper == "*")
		{
			return M_a * M_b;
		}
		//如果想扩展新的功能,需要修改源码
		//在真实开发中,提倡 开闭原则
		// 开闭原则: 对扩展进行开发,对修改进行关闭
		//
	}
	
	int M_a = 0;//操作数1
	int M_b = 0;//操作数2
};
//利用多态实现计算器
// 多态好处
// 1.组织结构清晰
// 2.可读性强
// 3.对于前期和后期扩展以及维护性高
//实现计算器抽象类
class AbstractCalculator
{
public:
	AbstractCalculator()
	{
		Ma = 100;
		Mb = 100;
	}
	virtual int Getret()
	{
		return 0;
	}
	int Ma;
	int Mb;
};
//加法计算器类
class Addcaculator :public AbstractCalculator
{
public:
	int Getret()
	{
		return Ma + Mb;
	}
};
//减法计算器类
class Subcaculator :public AbstractCalculator
{
public:
	int Getret()
	{
		return Ma - Mb;
	}
};
//乘法计算器类
class Mulcaculator :public AbstractCalculator
{
public:
	int Getret()
	{
		return Ma * Mb;
	}
};
void test()
{
	Caculator C;
	C.M_a = 12;
	C.M_b = 11;
	cout <<C.M_a<<" + "<<C.M_b<<" = "<< C.getret("+") << endl;
	cout <<C.M_a<<" - "<<C.M_b<<" = "<< C.getret("-") << endl;
	cout <<C.M_a<<" * "<<C.M_b<<" = "<< C.getret("*") << endl;
}
void test02()
{
	//多态使用条件
	//父类指针或引用指向子类对象
	AbstractCalculator* abc = new Addcaculator;
	abc->Ma = 100;
	abc->Mb = 100;
	cout << abc->Ma << " + " << abc->Mb << " = " << abc->Getret() << endl;
	//用完后记得清理指针
	delete abc;
	abc = new Subcaculator;
	abc->Ma = 100;
	abc->Mb = 100;
	cout << abc->Ma << " - " << abc->Mb << " = " << abc->Getret() << endl;
	delete abc;
	abc = new Mulcaculator;
	abc->Ma = 100;
	abc->Mb = 10;
	cout << abc->Ma << " * " << abc->Mb << " = " << abc->Getret() << endl;
}
int main()
{
	//test()
	test02();
	return 0;
}