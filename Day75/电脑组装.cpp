#include<iostream>
using namespace std;
//抽象零件类
//CPU类
class CPU
{
public:
	//抽象计算函数
	virtual void calculate() = 0;
};
//抽象显卡类
class VideoCard
{
public:
	//抽象显示函数
	virtual void display() = 0;
};
//抽象内存条类
class Memory
{
public:
	//抽象存储函数
	virtual void storage() = 0;
};
//抽象电脑类
class Computer
{
public:
	Computer(CPU* cpu, VideoCard* vc, Memory* mem)
	{
		M_CPU = cpu;
		M_vc = vc;
		M_mem = mem;
	}
	void work()
	{
		M_CPU->calculate();
		M_vc->display();
		M_mem->storage();

	}
	~Computer()
	{
		if (M_CPU != NULL)
		{
			delete M_CPU;
			M_CPU = NULL;
		}
		if (M_vc != NULL)
		{
			delete M_vc;
			M_vc = NULL;
		}
		if (M_mem != NULL)
		{
			delete M_mem;
			M_mem = NULL;
		}
	}
private:
	CPU* M_CPU;
	VideoCard* M_vc;
	Memory* M_mem;
};
class IntelCPU :public CPU
{
public:
	void calculate()
	{
		cout << "IntelCPU开始计算了" << endl;
	}
};
class IntelVideoCard :public VideoCard
{
public:
	void display()
	{
		cout << "IntelVideoCard开始显示了" << endl;
	}
};
class IntelMemory :public Memory
{
public:
	void storage()
	{
		cout << "IntelMemory开始存储了" << endl;
	}
};
class LenovoCPU :public CPU
{
public:
	void calculate()
	{
		cout << "LenovoCPU开始计算了" << endl;
	}
};
class LenovoVideoCard :public VideoCard
{
public:
	void display()
	{
		cout << "LenovoVideoCard开始显示了" << endl;
	}
};
class LenovoMemory :public Memory
{
public:
	void storage()
	{
		cout << "LenovoMemory开始存储了" << endl;
	}
};
void test()
{
	CPU* intelcpu = new IntelCPU;
	VideoCard* intelvideocard = new IntelVideoCard;
	Memory* intelmemory = new IntelMemory;
	Computer* computer1 = new Computer(intelcpu, intelvideocard, intelmemory);
	cout << "第一台电脑开始工作了" << endl;
	computer1->work();
	delete computer1;
	cout << "------------------------" << endl;
	Computer* computer2 = new Computer(new LenovoCPU, new LenovoVideoCard, new LenovoMemory);
	cout << "第二台电脑开始工作了" << endl;
	computer2->work();
	delete computer2;
	cout << "------------------------" << endl;
	Computer* computer3 = new Computer(new LenovoCPU, new IntelVideoCard, new LenovoMemory);
	cout << "第三台电脑开始工作了" << endl;
	computer3->work();
	delete computer3;

}
int main()
{
	test();
	return 0;
}