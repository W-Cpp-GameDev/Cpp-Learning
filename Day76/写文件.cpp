#include<iostream>
using namespace std;
#include<fstream>
int main()
{
	//1.包含头文件
	//2.创建流对象
	ofstream ofs;
	//3.指定打开方式
	//4.写内容
	ofs.open("test.txt", ios::out);
	ofs << "轻轻的,我走了,正如我轻轻的来" << endl;
	ofs << "大卫科波菲尔" << endl;
	ofs << "谁不想出人头地" << endl;
	//5.关闭文件
	ofs.close();
	return  0;
}