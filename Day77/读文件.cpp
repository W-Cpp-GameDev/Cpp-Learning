#include<iostream>
using namespace std;
#include<fstream>
#include<string>
//文本文件 读文件
void test()
{
	ifstream ifs;
	ifs.open(R"(D:\Github_Coding\Cpp-Learning\Day76\test.txt)", ios::in);
	if (!ifs.is_open())
	{
	    
		cout << "文件打开失败" << endl;
		return;
	}
	//读数据
	//1.
	//char buf[1024] = { 0 };
	//while (ifs>> buf)
	//{
	//	cout << buf << endl;;
	//}
	//2.
	//char buff[1024] = { 0 };
	//while (ifs.getline(buff, sizeof(buff)))
	//{
	//	cout << buff << endl;
	//}
	//3.
	//string buf;
	//while (getline(ifs,buf))
	//{
	//	cout << buf << endl;
	//}
	//4.
	char c;
	while (( c = ifs.get() ) != EOF)
	{
		cout << c ;
	}
	ifs.close();

}

int main()
{
	test();
	return 0;
}