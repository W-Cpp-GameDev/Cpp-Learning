#include"manager.h"
Manager::Manager(int id, string name, int Did)
{
	this->m_Id = id;
	this->m_name = name;
	this->m_DeptId = Did;
}
//显示个人信息
void Manager::ShowInfo()
{
	cout << "职工编号: " << this->m_Id << "\t职工姓名: " << this->m_name << "\t岗位: " << this->getDeptId() << "\t岗位职责: "
		<< "完成老板交给的任务,并下发任务给普通员工" << endl;
}
//获取岗位名称
string Manager::getDeptId()
{
	return string("经理");
}