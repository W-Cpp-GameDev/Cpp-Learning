#include<iostream>
using namespace std;
//动物类
class Animal { 
public:
	int M_age = 18;
};
//利用虚继承 解决 菱形继承问题
// 继承之前 加上 virtual 关键字 变为虚继承
// Animal 类称为 虚基类
//羊类
class Sheep:virtual public Animal{};
//驼类
class Camel:virtual public Animal{};
//羊驼
class SheepCamel:public Sheep,public Camel{};
void test()
{
	SheepCamel SC;
	SC.Sheep::M_age = 11;
	SC.Camel::M_age = 18;
	//当菱形继承时，两个父类拥有相同数据，需要加作用域区分
	cout << "SC.Sheep::M_age = " << SC.Sheep::M_age << endl;
	cout << "SC.Camel::M_age = " << SC.Camel::M_age << endl;
	//这份数据我们知道有一份即可，菱形继承导致数据有两份，造成资源浪费
	cout << "SC.M_age = " << SC.M_age << endl;
}
int main()
{
	test();
	return 0;
}