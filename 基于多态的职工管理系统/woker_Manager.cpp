#include"woker_Manager.h"
#include <limits>
#include<iostream>
WokerManager::WokerManager()
{
	this->m_EmpNum = 0;
	this->m_EmpArry = nullptr;
	this->m_FileEmp = true;
	getEmpNum();
	//1.文件不存在
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
	if (!ifs.is_open())
	{
		cout << "文件不存在" << endl;
		//文件初始化
		this->m_EmpNum = 0;
		this->m_EmpArry = nullptr;
		//初始化文件是否为空
		this->m_FileEmp = true;
		ifs.close();
		return;
	}
	//2.文件为空
	char ch;
	ifs >> ch;
	if (ifs.eof())
	{
		cout << "文件为空" << endl;
		this->m_EmpNum = 0;
		this->m_EmpArry = nullptr;
		this->m_FileEmp = true;
		getEmpNum();
		ifs.close();
		return;
	}
	//3.文件存在并记录
	int num = this->getEmpNum();
	cout << "当前职工人数为: " << num << endl;
	this->m_EmpNum = num;
	this->m_FileEmp = false;
	//开辟空间
	this->m_EmpArry = new Woker * [this->m_EmpNum];
	//将文件中的数据保存到数组中
	this->init_Emp();
	for (int i = 0; i < this->m_EmpNum; i++)
	{
		cout << "职工编号: " << this->m_EmpArry[i]->m_Id
			<< " 职工姓名: " << this->m_EmpArry[i]->m_name
			<< " 部门编号: " << this->m_EmpArry[i]->m_DeptId << endl;
	}
	
}

//保存文件
void WokerManager::save()
{
	ofstream ofs;
	ofs.open(FILENAME, ios::out);
	for (int i = 0;i < this->m_EmpNum;i++)
	{
		ofs << this->m_EmpArry[i]->m_Id << " "
			<< this->m_EmpArry[i]->m_name << " "
			<< this->m_EmpArry[i]->m_DeptId << endl;
	}
	ofs.close();
}
int WokerManager::getEmpNum()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
	int id;
	string name;
	int dId;
	this->m_EmpNum = 0;
	while (ifs >> id && ifs >> name && ifs >> dId)
	{
		this->m_EmpNum++;
	}
	ifs.close();
	cout << "当前职工人数为: " << this->m_EmpNum << endl;
	return this->m_EmpNum;
}
//初始化员工
void WokerManager::init_Emp()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
	int id;
	string name;
	int dId;
	int index = 0;
	while (ifs >> id && ifs >> name && ifs >> dId)
	{
		Woker* worker = NULL;
		if (dId == 1)
		{
			worker = new Employee(id, name, dId);
		}
		else if (dId == 2)
		{
			worker = new Manager(id, name, dId);
		}
		else if (dId == 3)
		{
			worker = new Boss(id, name, dId);
		}
		this->m_EmpArry[index] = worker;
		index++;
	}
	ifs.close();
}
//显示职工
void WokerManager::Show_Emp()
{
	if (this->m_FileEmp)
	{
		cout << "文件不存在或记录为空" << endl;
		system("pause");
		system("cls");
	}
	else
	{
		for (int i = 0; i < this->m_EmpNum; i++)
		{
			this->m_EmpArry[i]->ShowInfo();
		}
	}
	system("pause");
	system("cls");
}
void WokerManager::Del_Emp()
{
	if(this->m_FileEmp)
	{
		cout << "文件不存在" << endl;
		return;
	}
	int	i = -1;
	cout << "请输入您要删除的职工编号" << endl;
	cin >> i;
	int index = isExist(i);
	if (index != -1)
	{
		delete this->m_EmpArry[index];
		for (int j = index;j < this->m_EmpNum - 1;j++)
		{
			this->m_EmpArry[j] = this->m_EmpArry[j + 1];
		}
		this->m_EmpNum--;
		this->save();
		cout << "删除成功" << endl;
	}
	else
	{
		cout << "查无此人" << endl;
	}
	system("pause");
	system("cls");
}
//判断职工是否存在,存在返回职工在数组中的位置,不存在返回-1
int WokerManager::isExist(int id)
{
	int index = -1;
	for (int i = 0;i < this->m_EmpNum;i++)
	{
		if (this->m_EmpArry[i]->m_Id == id)
		{
			return i;
		}
	}
	return index;
}
//修改职工
void WokerManager::Mod_Emp()
{
	//判断文件是否存在
	if (this->m_FileEmp)
	{
		cout << "文件不存在或记录为空" << endl;
		return;
	}
	else
	{
		cout << "请输入您要修改的职工编号" << endl;
		int newid;
		cin >> newid;
		//判断职工是否存在
		int index = isExist(newid);
		//如果存在,修改职工信息
		if (index != -1)
		{
			cout << "请输入新的职工编号: ";
			int newId;
			string newName;
			int newDeptId;
			cin >> newId;

			cout << "请输入新的职工姓名: ";
			cin >> newName;
			cout << "请输入新的职工部门编号: ";
			cout << "1.普通职工 2.经理 3.老板" << endl;
			cin >> newDeptId;
			Woker* newWorker = nullptr;
			switch (newDeptId)
			{
			case 1:
				newWorker = new Employee(newId, newName, 1);
				break;
			case 2:
				newWorker = new Manager(newId, newName, 2);
				break;
			case 3:
				newWorker = new Boss(newId, newName, 3);
				break;
			default:
				cout << "无效的部门编号，修改已取消" << endl;
				return;
			}
			delete this->m_EmpArry[index];
			this->m_EmpArry[index] = newWorker;
			this->save();
			cout << "修改成功" << endl;
		}
		else
		{
			cout << "查无此人" << endl;
		}
		system("pause");
		system("cls");
	}

}
///查找职工
void WokerManager::Find()
{
	//是否能打开文件
	if (this->m_FileEmp)
	{
		cout << "文件无法打开或为空" << endl;
		system("pause");
		system("cls");
		return;
	}

	cout << "请选择您要查找的方式" << endl;
	cout << "1 按编号查找  -  2 按名字查找" << endl;
	int select = 0;
	cin >> select;

	bool found = false;
	switch (select)
	{
	case 1:
	{
		cout << "请输入您要查找的编号" << endl;
		int id;
		cin >> id;
		int index = this->isExist(id);
		if (index == -1)
		{
			cout << "查无此人，请重新输入" << endl;
		}
		else
		{
			this->m_EmpArry[index]->ShowInfo();
			found = true;
		}
		break;
	}
	case 2:
	{
		cout << "请输入您要查找的姓名" << endl;
		string name;
		cin >> name;
		for (int i = 0; i < this->m_EmpNum; i++)
		{
			if (this->m_EmpArry[i]->m_name == name)
			{
				this->m_EmpArry[i]->ShowInfo();
				found = true;
			}
		}
		if (!found)
		{
			cout << "查无此人，请重新输入" << endl;
		}
		break;
	}
	default:
		cout << "无效的查找方式" << endl;
		break;
	}

	system("pause");
	system("cls");
}
//按编号排序
void WokerManager::Sort_Emp()
{
	//文件是否能打开或为空
	if (this->m_FileEmp)
	{
		cout << "error" << endl;
		system("pause");
		system("cls");
	}
	else
	{
		cout << "请选择排序方式" << endl;
		cout << "1.按编号升序" << endl;
		cout << "2.按编号降序" << endl;
		int select = 0;
		cin >> select;
		for (int i = 0;i < this->m_EmpNum;i++)
		{
			int minOrmax = i;
			for (int j = i + 1;j < this->m_EmpNum;j++)
			{
				if (select == 1)
				{
					if (this->m_EmpArry[minOrmax]->m_Id > this->m_EmpArry[j]->m_Id)
					{
						minOrmax = j;
					}
					
				}
				else
				{
					if (this->m_EmpArry[minOrmax]->m_Id < this->m_EmpArry[j]->m_Id)
					{
						minOrmax = j;
					}
				}
				if (i != minOrmax)
				{
					Woker* temp = this->m_EmpArry[i];
					this->m_EmpArry[i] = this->m_EmpArry[minOrmax];
					this->m_EmpArry[minOrmax] = temp;
				}
			}
		}
		this->save();
		this->Show_Emp();
	}
}
//清空文件
void WokerManager::clean_file()
{
	cout << "确定要清空文件么" << endl;
	cout << "1.确定" << endl;
	cout << "2.返回" << endl;
	int select = 0;
	cin >> select;
	if (select == 1)
	{
		ofstream ofs(FILENAME, ios::trunc);//删除文件后重建
		ofs.close();
		if (this->m_EmpArry != NULL)
		{
			//删除堆区的每个职工对象
			for (int i = 0;i < this->m_EmpNum;i++)
			{
				delete this->m_EmpArry[i];
				this->m_EmpArry[i] = NULL;
			}
			//删除堆区数组指针
			delete[] this->m_EmpArry;
			this->m_EmpArry = NULL;
			this->m_EmpNum = 0;
			this->m_FileEmp = true;
		}
		cout << "清空成功" << endl;
	}
	else
	{
		system("pause");
		system("cls");
	}
}
WokerManager::~WokerManager()
{
	for (int i = 0; i < this->m_EmpNum; i++)
	{
		delete this->m_EmpArry[i];
	}
	this->m_EmpArry = nullptr;
	this->m_EmpNum = 0;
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
	if (cin.fail())
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "您输入的数字有误" << endl;
		return;
	}
	if (addnum > 0 && this->m_EmpNum >= 0 && addnum <= numeric_limits<int>::max() - this->m_EmpNum)
	{
		//添加
		//计算添加的新空间的大小
		int newSize = this->m_EmpNum + addnum;//新空间大小 = 原来记录人数 + 新增人数

		//开辟临时新空间
		Woker** newSpace = new Woker * [static_cast<size_t>(newSize)]();
		//将原来空间下的数据,拷贝到新空间下
		for (int i = 0;i < this->m_EmpNum;i++)
		{
			newSpace[i] = this->m_EmpArry[i];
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
			while (cin.fail() || dSelect < 1 || dSelect > 3)
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "岗位选择无效，请输入1、2或3" << endl;
				cin >> dSelect;
			}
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
				cout << "岗位选择无效，添加已取消" << endl;
				return;
			}
			//将创建职工职责,保存到数组中
			int newIndex = this->m_EmpNum + i;
			if (newIndex < 0 || newIndex >= newSize)
			{
				delete woker;
				cout << "职工数量计算错误，添加已取消" << endl;
				return;
			}
			newSpace[newIndex] = woker;

		}

		//更新职工数组
		delete[] this->m_EmpArry;
		this->m_EmpArry = newSpace;
		//更改新的职工人数
		this->m_EmpNum = newSize;
		this->m_FileEmp = false;
		//提示添加成功
		cout << "恭喜哦添加成功" << addnum << "名职工" << endl;
		this->save();
	}
	else
	{
		cout << "您输入的数字有误" << endl;
	}
}
