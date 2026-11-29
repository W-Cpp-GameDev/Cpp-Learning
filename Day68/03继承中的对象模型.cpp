#include<iostream>
using namespace std;
class Base
{
public:
	int M_A = 0;
protected:
	int M_B = 0;
private:
	int M_C = 0;

};
class Son :public Base
{
public:
	int MM = 0;
};
//利用开发者命令提示工具查看对象模型
//跳转盘符  F: (如果需要跳转盘符，输入 盘名称: 再回车)
//跳转文件路径  cd 具体路径下（这里是 D:\Github_Coding\Cpp-Learning\Day68）
//查看命名
// cl /d1 reportSingleClassLayout类名   c + L的小写 d + 数字 1
void test()
{
	//16
	//父类中所有非静态成员属性都会被子类继承下去
	//父类中私有成员属性，是被编译器隐藏了，因此访问不到，但确实被继承下去了
	cout << "sizeof(Son) = " << sizeof(Son) << endl;
}
int main()
{
	test();
	return 0;
}