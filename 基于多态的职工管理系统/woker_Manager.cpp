#include"woker_Manager.h"
WokerManager::WokerManager()
{
	//1.文件不存在
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
	if (!ifs.is_open())
	{
		cout << "文件不存在" << endl;
		//文件初始化
		this->m_EmpNum = 0;
		this->m_EmpArry = NULL;
		//初始化文件是否为空
		this->m_FileEmp = true;
		ifs.close();
		return;
	}
	
	
}
//保存文件
void WokerManager::save()
{
	ofstream ofs;
	ofs.open("FILENAME", ios::out);
	for (int i = 0;i < this->m_EmpNum;i++)
	{
		ofs << this->m_EmpArry[i]->m_Id << " "
			<< this->m_EmpArry[i]->m_name << " "
			<< this->m_EmpArry[i]->m_DeptId << endl;
	}
	ofs.close();
}
WokerManager::~WokerManager()
{

}
//菜单展示
void WokerManager::ShowMenu()
{
	cout << "********** 欢迎使用职工管理系统！***********" << endl;
	cout << "************** 0.退出管理系统 **************" << endl;
	cout << "************** 1.增加职工信息 **************" << endl;
	cout << "************** 2.显示职工信息 **************" << endl;
	cout << "************** 3.删除职工信息 **************" << endl;
	cout << "************** 4.修改职工信息 **************" << endl;
	cout << "************** 5.查找职工信息 **************" << endl;
	cout << "************** 6.按照编号排序 **************" << endl;
	cout << "************** 7.清空职工信息 **************" << endl;
	cout << "********************************************" << endl;
}
//退出函数
void WokerManager::ExitSystem()
{
	cout << "欢迎下次使用" << endl;
	system("pause");
	exit(0);
}
void WokerManager::Addnum()
{
	cout << "请输入您要添加的职工数量" << endl;
	int addnum = 0;
	cin >> addnum;
	if (addnum > 0)
	{
		//添加
		//计算添加的新空间的大小
		int newSize = this->m_EmpNum + addnum;//新空间大小 = 原来记录人数 + 新增人数

		//开辟新空间
		Woker** newSpace = new Woker * [newSize];
		//将原来空间下的数据,拷贝到新空间下
		if (this->m_EmpArry != NULL)
		{
			for (int i = 0;i < this->m_EmpNum;i++)
			{
				newSpace[i] = this->m_EmpArry[i];
			}
		}
		//批量添加新数据
		for (int i = 0;i < addnum ; ++i)
		{
			int id;
			string name;
			int dSelect;
			cout << "请输入第" << i + 1 << "个职工编号" << endl;
			cin >> id;
			cout << "请输入第" << i + 1 << "个职工姓名" << endl;
			cin >> name;
			cout << "请选择该职工岗位" << endl;
			cout << "1,普通职工" << endl;
			cout << "2,经理" << endl;
			cout << "3,老板" << endl;
			cin >> dSelect;
			Woker* woker = NULL;
			switch (dSelect)
			{
			case 1:
				woker = new Employee(id, name, 1);
				break;
			case 2:
				woker = new Manager(id, name, 2);
				break;
			case 3:
				woker = new Boss(id, name, 3);
				break;
			default:
				break;
			}
			//将创建职工职责,保存到数组中
			newSpace[this->m_EmpNum + i] = woker;
			//释放原有内存
			delete[] this->m_EmpArry;
			//更改新空间指向
			this->m_EmpArry = newSpace;
			//更改新的职工人数
			this->m_EmpNum = newSize;
			//提示添加成功
			cout << "恭喜哦添加成功" << addnum<<"名职工" << endl;
			this->save();

		}
	}
	else
	{
		cout << "您输入的数字有误" << endl;
	}
}
