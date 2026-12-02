#include<iostream>
using namespace std;
//动物类
class Animal
{
public:
	virtual void speak()
	{
		cout << "动物在说话" << endl;
	}
};
//猫类
class coke :public Animal
{
public:
	void speak()
	{
		cout << "小猫在说话" << endl;
	}
};
//狗类
class dog :public Animal
{
public:
	//重写  函数返回值类型 函数名  参数列表  完全相同
	void speak()
	{
		cout << "小狗在说话" << endl;
	}
};
//地址早绑定,在编译阶段确定函数地址
//若想执行让猫说话,那么这个函数地址就不能提前绑定,需要在运行阶段进行绑定,及地址晚绑定

//动态多态满足条件
//1.有继承关系
//2,子类重写父类的虚函数

//动态多态的使用
//父类的指针或引用,指向子类对象
void dospeak(Animal &animal)
{
	animal.speak();
}
void test()
{
	coke cat;
	dospeak(cat);
	dog Dog;
	dospeak(Dog);
}
int main()
{
	test();
	return 0;
}