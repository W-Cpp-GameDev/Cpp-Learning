#include<iostream>
using namespace std;
class Animal
{
public:
	virtual void speak() = 0;
	Animal()
	{
		cout << "Animal的构造函数" << endl;
	}
	//利用虚析构  可以解决 父类指针释放子类对象时不干净的问题
	//virtual ~Animal()
	//{
	//	cout << "Animal的析构函数" << endl;
	//}
	//纯虚析构
	//既要声明也要实现
	//有了纯虚析构后,这个类也属于抽象类,无法实例化对象
	virtual ~Animal() = 0;
};

Animal::~Animal()
{
	cout << "Animal的纯虚析构函数" << endl;
}
class Cat :public Animal
{
public:
	Cat(string name)
	{
		cout << "Cat的构造函数" << endl;
		M_name = new  string(name);
	}
	~Cat()
	{
		cout << "Cat的析构函数" << endl;
		if (!M_name == NULL)
		{
			delete M_name;
			M_name = NULL;
		}
	}
	virtual void speak()
	{
		cout << *M_name << "小猫在说话" << endl;
	}
	string *M_name;
};
void test()
{
	Animal* animal = new Cat("Tom");
	animal->speak();
	delete animal;
}
int main()
{
	test();
	return 0;
}