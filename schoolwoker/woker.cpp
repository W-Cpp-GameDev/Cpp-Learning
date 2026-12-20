#include<iostream>
using namespace std;
#include<vector>
#include<fstream>
void readfile(vector<int>& chest, vector<int>& watch)
{
	ifstream  finchest;
	finchest.open("D:\\Github_Coding\\Cpp-Learning\\schoolwoker\\chest.txt", ios::in);
	if (!finchest.is_open())
	{
		cout << "error" << endl;
	}
	int value;
	while (finchest >> value)
	{
		chest.push_back(value);
	}
	finchest.close();
	ifstream  finwatch;
	finwatch.open("D:\\Github_Coding\\Cpp-Learning\\schoolwoker\\watch.txt", ios::in);
	if (!finwatch.is_open())
	{
		cout << "error" << endl;
	}
	while (finwatch >> value)
	{
		watch.push_back(value);
	}
	finwatch.close();
}
//清洗数据
void cleanData(vector<int>& chest, vector<int>& watch)
{
	// 数据清洗逻辑
	for (int i = 0; i < chest.size(); i++)
	{
		if (chest[i] > 220&& chest[i] < 40)
		{
			chest.erase(chest.begin() + i);
			i--;
		}
	}
	for (int i = 0; i < watch.size(); i++)
	{
		if (watch[i] > 220&& watch[i] < 40)
		{
			watch.erase(watch.begin() + i);
			i--;
		}
	}
}		

int main()
{
	//读取数据到动态数组
	vector<int> chest = {};
	vector<int> watch = {};
	readfile(vector<int>&chest, vector<int>&watch);
	cleanData(vector<int>&chest, vector<int>&watch);
	//输出清洗后的数据
	for (int i = 0; i < chest.size(); i++)
	{
		cout << chest[i] << " ";
	}
	for (int i = 0; i < watch.size(); i++)
	{
		cout << watch[i] << " ";
	}
	return 0;
}