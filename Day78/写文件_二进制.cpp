#include<iostream>
using namespace std;
#include<fstream>
class Person
{
public:
	char Name[64];
	int Age;
};
void test()
{
	ofstream ofs("binary.txt", ios::binary | ios::out);
	Person p = { "zhang",18 };
	ofs.write((const char*)&p, sizeof(p));
}
int main()
{
	test();
	return 0;
}