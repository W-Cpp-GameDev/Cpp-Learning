#include"employee.h"
Employee::Employee(int id, string name, int Deptid)
{
	this->m_Id = id;
	this->m_name = name;
	this->m_DeptId = Deptid;
}
	//显示个人信息
void Employee::ShowInfo()
{
	cout << "职工编号: " << this->m_Id << "\t职工姓名: " << this->m_name << "\t岗位: " << this->getDeptId() << "\t岗位职责: "
		<< "完成经理交给的任务" << endl;
}
	//获取岗位名称
string Employee::getDeptId()
{
	return string("员工");
}