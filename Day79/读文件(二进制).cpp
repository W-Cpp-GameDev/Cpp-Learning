#include<iostream>
using namespace std;
#include<fstream>
class Person
{
public: 
	char Name[64];
	int Age;
};
int main()
{
	ifstream ifs;
	ifs.open("D:\\Github_Coding\\Cpp-Learning\\Day78\\binary.txt", ios::in | ios::binary);
	if (!ifs.is_open())
	{
		cout << "文件打开失败" << endl;
	}
	Person p;
	ifs.read((char*)&p, sizeof(Person));
	{
		cout << p.Name <<" "<<p.Age<< endl;
	}
	ifs.close();
	return 0;
}