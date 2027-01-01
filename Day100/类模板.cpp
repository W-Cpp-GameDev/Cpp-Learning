#include<iostream>
using namespace std;
#include<string>
template<class Nametype , class Agetype>
class Person
{
public:
	Person(Nametype name, Agetype age)
	{
		this->name = name;
		this->age = age;
	}
	void show()
	{
		cout << "name:" << name << endl;
		cout << "age:" << age << endl;
	}
	Nametype name;
	Agetype age;
};
void test01()
{
	Person<string, int> p1("闪耀迪迦", 20000);
	p1.show();
}
int main()
{
	test01();
	return 0;
}