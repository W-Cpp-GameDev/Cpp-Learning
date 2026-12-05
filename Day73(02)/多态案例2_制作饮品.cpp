#include<iostream>
using namespace std;
class AbstractDrinking
{
public:
	//煮水
	virtual void Boil() = 0;
	//冲泡
	virtual void Brew() = 0;
	//倒入杯中
	virtual void Putcup() = 0;
	//放入辅料
	virtual void Putsomething() = 0;
	virtual void makeDrink()
	{
		Boil();
		Brew();
		Putcup();
		Putsomething();
	}
};
class Coffe :public AbstractDrinking
{
public:
	//煮水
	virtual void Boil()
	{
		cout << "煮农夫山泉" << endl;
	}
	//冲泡
	virtual void Brew()
	{
		cout << "冲泡咖啡" << endl;
	}
	//倒入杯中
	virtual void Putcup()
	{
		cout << "倒入咖啡杯中" << endl;
	}
	//放入辅料
	virtual void Putsomething()
	{
		cout << "放入牛奶和糖" << endl;
	}
};
class Tea :public AbstractDrinking
{
public:
	//煮水
	virtual void Boil()
	{
		cout << "煮哇哈哈" << endl;
	}
	//冲泡
	virtual void Brew()
	{
		cout << "冲泡茶水" << endl;
	}
	//倒入杯中
	virtual void Putcup()
	{
		cout << "倒入茶杯中" << endl;
	}
	//放入辅料
	virtual void Putsomething()
	{
		cout << "放入枸杞" << endl;
	}
};
void doWork(AbstractDrinking* abs)
{
	abs->makeDrink();
	delete abs;
}
void test()
{
	doWork(new Coffe);//AbstractDrinking * abs = new Coffe
	cout << "---------------------------" << endl;
	doWork(new Tea);
}
int main()
{
	test();
	return 0;
}