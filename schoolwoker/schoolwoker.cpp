#include<iostream>
using namespace std;
#include<vector>
#include<fstream>
#include<cstdlib>
#include<cmath>
#include<algorithm>
/*一、教师提供的原始数据测试
测试目的：验证程序能否正确读取、清洗和分析原始数据。
输入数据：教师提供的chest_hr.txt和watch_hr.txt。
预期结果：正确读取数据，完成对齐、清洗和统计。
实际结果：填写程序实际运行结果。
测试结论：通过/未通过。

二、两个文件数据长度不同的测试
测试目的：验证程序能否正确对齐不同长度的数据。
输入数据：构造两个长度不同的测试文件。
预期结果：按照较短文件的长度进行对齐。
实际结果：填写实际运行结果。
测试结论：通过/未通过。

三、异常数据及边界值测试
测试目的：验证异常数据和边界值处理是否正确。
输入数据：包含小于40、大于220以及40、149、150、220等数据。
预期结果：异常数据整组丢弃，边界值按照规定区间处理。
实际结果：填写实际运行结果。
测试结论：通过/未通过。

四、绝对误差相同的记录排序测试
测试目的：验证相同绝对误差记录的排序处理。
输入数据：包含多条绝对误差相同的记录。
预期结果：排序结果符合程序规定，记录数据保持完整。
实际结果：填写实际运行结果。
测试结论：通过/未通过。

五、有效记录不足5条的测试
测试目的：验证有效记录少于5条时的导出功能。
输入数据：构造不足5条有效记录的测试文件。
预期结果：导出全部有效记录。
实际结果：填写实际运行结果。
测试结论：通过/未通过。

六、所有记录均无效或输入文件为空的测试
测试目的：验证程序处理空数据和全无效数据的能力。
输入数据：构造空文件或全部包含异常数据的文件。
预期结果：程序不发生异常退出，无法计算的指标输出NA。
实际结果：填写实际运行结果。
测试结论：通过/未通过。*/
struct Analysis
{
	double MAE = 0.0;
	double RMSE = 0.0;
	double Median = 0.0;
	double discardRate = 0.0;
	double MAElow = 0.0;
	double MAEhigh = 0.0;
	int max_abs_error = -1;
	int max_error_time_sec = -1;
	int low_count = 0;//低心率区间有效样本数
	double low_mae = 0.0;//低心率区间平均绝对误差
	int high_count = 0;//高心率区间有效样本数
	double high_mae = 0.0;//高心率区间平均绝对误差
};
struct HRRecord
{
	    int time_sec;
		int chest_hr;
		int watch_hr;
		int abs_error;
		int error;
		string hr_zone;
};
//读取数据到动态数组
void readfile(vector<int>& chest, vector<int>& watch,string filechest, string filewatch)
{
	ifstream  finchest;
	finchest.open(filechest, ios::in);
	if (!finchest.is_open())
	{
		cout << "error" << endl;
		return;
	}
	int value;
	while (finchest >> value)
	{
		chest.push_back(value);
	}
	finchest.close();
	ifstream  finwatch;
	finwatch.open(filewatch, ios::in);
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
//写入新数组
vector<vector<int>> all = {};
void write(vector<int>& chest, vector<int>& watch,int count)
{
	for (int i = 0;i < count;i++)
	{
		vector<int> temp = {};
		temp.push_back(chest[i]);
		temp.push_back(watch[i]);
		all.push_back(temp);
	}
}

// 清洗数据，并存入 vector<HRRecord> records
void cleanData(vector<vector<int>>& all, vector<HRRecord>& records, Analysis& analysis)
{
	int allnum = all.size();
	int cleannum = 0;

	for (int i = 0; i < allnum; i++)
	{
		HRRecord rec;

		rec.time_sec = i + 1;
		rec.chest_hr = all[i][0];
		rec.watch_hr = all[i][1];

		// 判断数据是否有效
		if (rec.chest_hr < 40 || rec.chest_hr > 220 ||
			rec.watch_hr < 40 || rec.watch_hr > 220)
		{
			cleannum++;
			continue;
		}

		// 计算误差
		rec.abs_error = abs(rec.chest_hr - rec.watch_hr);
		rec.error = rec.watch_hr - rec.chest_hr;

		// 确定心率区间
		if (rec.chest_hr < 150)
		{
			rec.hr_zone = "Low";
		}
		else
		{
			rec.hr_zone = "High";
		}

		records.push_back(rec);
	}

	// 计算丢弃率
	if (allnum == 0)
	{
		analysis.discardRate = -1;
	}
	else
	{
		analysis.discardRate = (double)cleannum / allnum * 100;
	}
}

//读取清洗后的数据
void readCleanData(vector<HRRecord>& records)
{
	for (const auto& rec : records)
	{
		cout << "Time: " << rec.time_sec << ", Chest: " << rec.chest_hr << ", Watch: " << rec.watch_hr << ", Error: " << rec.abs_error << endl;	
	}

}
//计算平均绝对误差
void calculateMAE(const vector<HRRecord>& records, Analysis& analysis)
{
	if (records.empty())
	{
		cout << "No records to calculate MAE." << endl;
		return;
	}
	double totalError = 0.0;
	for (const auto& rec : records)
	{
		totalError += rec.abs_error;
	}
	double mae = totalError / records.size();
	cout << "Mean Absolute Error (MAE): " << mae << endl;
	analysis.MAE = mae;
	
}
//计算均方根误差
void calculateRMSE(const vector<HRRecord>& records, Analysis& analysis)
{
	if (records.empty())
	{
		cout << "No records to calculate RMSE." << endl;
		return;
	}
	double totalSquaredError = 0.0;
	for (const auto& rec : records)
	{
		totalSquaredError += rec.abs_error * rec.abs_error;
	}
	double rmse = sqrt(totalSquaredError / records.size());
	cout << "Root Mean Square Error (RMSE): " << rmse << endl;
	analysis.RMSE = rmse;
}
//计算误差中位数
void calculateMedianError(const vector<HRRecord>& records, Analysis& analysis)
{
	if (records.empty())
	{
		cout << "No records to calculate Median Error." << endl;
		return;
	}
	vector<int> errors;
	for (const auto& rec : records)
	{
		errors.push_back(rec.abs_error);
	}
	sort(errors.begin(), errors.end());
	double median;
	size_t size = errors.size();
	if (size % 2 == 0)
	{
		median = (errors[size / 2 - 1] + errors[size / 2]) / 2.0;
	}
	else
	{
		median = errors[size / 2];
	}
	cout << "Median Absolute Error: " << median << endl;
	analysis.Median = median;
}
//冒泡排序
void bubblleSort(vector<HRRecord>& records)
{
	size_t n = records.size();
	if (n < 2)
	{
		return;
	}
	for (int i = 0;i < n - 1;i++)
	{
		for (int j = 0;j < n - i - 1;j++)
		{
			if (records[j].abs_error < records[j + 1].abs_error)
			{
				int temp_time = records[j].time_sec;
				records[j].time_sec = records[j + 1].time_sec;
				records[j + 1].time_sec = temp_time;
				int temp_chest = records[j].chest_hr;
				records[j].chest_hr = records[j + 1].chest_hr;	
				records[j + 1].chest_hr = temp_chest;
				int temp_watch = records[j].watch_hr;
				records[j].watch_hr = records[j + 1].watch_hr;
				records[j + 1].watch_hr = temp_watch;
				int temp_error = records[j].abs_error;	
				records[j].abs_error = records[j + 1].abs_error;
				records[j + 1].abs_error = temp_error;
				int temp_error2 = records[j].error;
				records[j].error = records[j + 1].error;
				records[j + 1].error = temp_error2;
				string temp_zone = records[j].hr_zone;
				records[j].hr_zone = records[j + 1].hr_zone;
				records[j + 1].hr_zone = temp_zone;
			}
		}
	}
	//输出排序后的结果
	for (const auto& rec : records)
	{
		cout << "Time: " << rec.time_sec << ", Chest: " << rec.chest_hr << ", Watch: " << rec.watch_hr << ", Error: " << rec.abs_error << endl;
	}
}
//误差最大的前五条
void topFiveErrors(const vector<HRRecord>& records)
{
	if (records.size() < 5&&records.size() > 0)
	{
		for (int i = 0; i < records.size(); i++)
		{
			cout << "Time: " << records[i].time_sec << ", Chest: " << records[i].chest_hr << ", Watch: " << records[i].watch_hr << ", Error: " << records[i].abs_error << endl;
		}
		return;
	}
	else if (records.size() == 0)
	{
		cout << "No records to display." << endl;
		return;
	}
	cout << "Top Five Errors:" << endl;
	for (int i = 0; i < 5; i++)
	{
		cout << "Time: " << records[i].time_sec << ", Chest: " << records[i].chest_hr << ", Watch: " << records[i].watch_hr << ", Error: " << records[i].abs_error << endl;
	}
}
//区间划分并计数
void countIN(vector<HRRecord>& records, Analysis& analysis)
{
	int low = 0;
	int high = 0;
	int sumlow = 0;
	int sumhigh = 0;
	for(const auto&rec:records)
	{
		if(rec.chest_hr < 150&&rec.chest_hr >= 40)
		{
			low++;
			sumlow += rec.abs_error;
			
		}
		else if(rec.chest_hr >= 150&&rec.chest_hr <= 220)
		{
			high++;
			sumhigh += rec.abs_error;
	
		}
	}
	//MAE
	if (low > 0)
	{
		double MAElow = static_cast<double>(sumlow) / low;
		cout << "Records with low error (< 150 and >= 40): " << low << " Mean Absolute Error for low error records: " << MAElow << endl;
	}
	else
	{
		cout << "No records with low error (< 150 and >= 40)." << endl;
	}
	if (high > 0)
	{
		double MAEhigh = static_cast<double>(sumhigh) / high;
		cout << "Records with high error (>= 150): " << high << " Mean Absolute Error for high error records: " << MAEhigh << endl;
	}
	else
	{
		cout << "No records with high error (>= 150)." << endl;
	}
	analysis.low_count = low;
	analysis.high_count = high;
	analysis.low_mae = low > 0 ? static_cast<double>(sumlow) / low : -1.0;
	analysis.high_mae = high > 0 ? static_cast<double>(sumhigh) / high : -1.0;
}
// 1. cleaned_hr_data.csv：保存清洗后的有效数据。
void savenums(vector<HRRecord>& records)
{
	ofstream outfile1("cleaned_hr_data.csv");
	if (!outfile1.is_open())
	{
		cout << "Failed to open cleaned_hr_data.csv for writing." << endl;
		return;
	}
	for (int i = 0; i + 1 < records.size(); i++)
	{
			
			for (int j = 0;j + 1< records.size() - i;j++)
			{
				if (records[j].time_sec > records[j + 1].time_sec)
				{
					int temp_time = records[j].time_sec;
					records[j].time_sec = records[j + 1].time_sec;
					records[j + 1].time_sec = temp_time;
					int temp_chest = records[j].chest_hr;
					records[j].chest_hr = records[j + 1].chest_hr;
					records[j + 1].chest_hr = temp_chest;
					int temp_watch = records[j].watch_hr;
					records[j].watch_hr = records[j + 1].watch_hr;
					records[j + 1].watch_hr = temp_watch;
					int temp_error = records[j].abs_error;
					records[j].abs_error = records[j + 1].abs_error;
					records[j + 1].abs_error = temp_error;
					int temp_error2 = records[j].error;
					records[j].error = records[j + 1].error;
					records[j + 1].error = temp_error2;
					string temp_zone = records[j].hr_zone;
					records[j].hr_zone = records[j + 1].hr_zone;
					records[j + 1].hr_zone = temp_zone;
				}
			}
	}
	outfile1 << "time_sec,chest_hr,watch_hr,error,abs_error,hr_zone" << endl;
	for (const auto& rec : records)
	{
		outfile1 << rec.time_sec << "," << rec.chest_hr << "," << rec.watch_hr << "," << rec.error << "," << rec.abs_error << "," << rec.hr_zone << endl;
	}
	outfile1.close();
}
// 2. top5.csv：保存误差最大的5条记录。
void saveTopFiveErrors(const vector<HRRecord>& records)
{
	ofstream outfile2("top5.csv");
	if (!outfile2.is_open())
	{
		cout << "Failed to open top5.csv for writing." << endl;
		return;
	}
	outfile2 << "Time,Chest HR,Watch HR,Absolute_Error" << endl;
	for (int i = 0; i < 5 && i < records.size(); i++)
	{
		const auto& rec = records[i];
		outfile2 << rec.time_sec << "," << rec.chest_hr << "," << rec.watch_hr << "," << rec.abs_error <<endl;
	}
	outfile2.close();
}
// 3. analysis.txt：保存统计分析结果，包括 MAE、RMSE、中位数、丢弃率和分组 MAE
void saveAnalysisResults(const Analysis& analysis, vector<int>& chest, vector<int>& watch, vector<HRRecord>& records, vector<vector<int>>& all)
{
	ofstream outfile3("analysis.txt");
	
	if (!outfile3.is_open())
	{
		cout << "Failed to open analysis.txt for writing." << endl;
		return;
	}
	    int chest_count = chest.size();
	    int watch_count = watch.size();
	    int aligned_count = chest_count < watch_count ? chest_count : watch_count;
	    int valid_count = records.size();
	    int discard_count = aligned_count - valid_count;
		double discard_rate_pct = aligned_count > 0
			? (static_cast<double>(discard_count) / aligned_count) * 100
			: -1.0;//数据丢弃率
		double mae = analysis.MAE;//平均绝对误差
		double rmse = analysis.RMSE;//均方根误差
		double median_abs_error = analysis.Median;//绝对误差中位数
		double max_abs_error = analysis.max_abs_error;//最大绝对误差
		double max_error_time_sec = analysis.max_error_time_sec;//最大误差发生的最早时间
		int low_count = analysis.low_count;//低心率区间有效样本数
		double low_mae = analysis.low_mae;//低心率区间平均绝对误差
		int high_count = analysis.high_count;//高心率区间有效样本数
		double high_mae = analysis.high_mae;//高心率区间平均绝对误差
		
		outfile3 << "Chest Count=" << chest_count << endl;
		outfile3 << "Watch Count=" << watch_count << endl;
		outfile3 << "Aligned Count=" << aligned_count << endl;
		outfile3 << "Valid Count=" << valid_count << endl;
		outfile3 << "Discard Count=" << discard_count << endl;
		if (aligned_count > 0)
		{
			outfile3 << "Discard Rate (%)=" << discard_rate_pct << endl;
		}
		else
		{
			outfile3 << "Discard Rate (%)=NA" << endl;
		}
		if (valid_count > 0)
		{
			outfile3 << "MAE=" << mae << endl;
			outfile3 << "RMSE=" << rmse << endl;
			outfile3 << "Median Absolute Error=" << median_abs_error << endl;
		}
		else
		{
			outfile3 << "MAE=NA" << endl;
			outfile3 << "RMSE=NA" << endl;
			outfile3 << "Median Absolute Error=NA" << endl;
		}
		if (analysis.max_abs_error != -1)
		{
			outfile3 << "Max Absolute Error=" << max_abs_error << endl;
		}
		else
		{
			outfile3 << "Max Absolute Error=NA" << endl;
		}
		if (analysis.max_error_time_sec != -1)
		{
			outfile3 << "Time of Max Error=" << max_error_time_sec << endl;
		}
		else
		{
			outfile3 << "Time of Max Error=NA" << endl;
		}
		outfile3 << "Low Heart Rate Count=" << low_count << endl;
		outfile3 << "High Heart Rate Count=" << high_count << endl;
		if (low_count > 0)
		{
			outfile3 << "Low MAE=" << low_mae << endl;
		}
		else
		{
			outfile3 << "Low MAE=NA" << endl;
		}
		if (high_count > 0)
		{
			outfile3 << "High MAE=" << high_mae << endl;
		}
		else
		{
			outfile3 << "High MAE=NA" << endl;
		}
}

void MaxAbsErrorTimeSec(const vector<HRRecord>& records, Analysis& analysis)
{
	if (records.empty())
	{
		cout << "No records to calculate Max Absolute Error and Time." << endl;
		analysis.max_abs_error = -1;
		analysis.max_error_time_sec = -1;
		return;
	}

	int max_abs_error = records[0].abs_error;
	int max_error_time_sec = records[0].time_sec;

	for (size_t i = 1; i < records.size(); i++)
	{
		if (records[i].abs_error > max_abs_error)
		{
			max_abs_error = records[i].abs_error;
			max_error_time_sec = records[i].time_sec;
		}
		else if (records[i].abs_error == max_abs_error &&
			records[i].time_sec < max_error_time_sec)
		{
			max_error_time_sec = records[i].time_sec;
		}
	}

	cout << "Max Absolute Error: " << max_abs_error
		<< ", Time of Max Error: " << max_error_time_sec << endl;

	analysis.max_abs_error = max_abs_error;
	analysis.max_error_time_sec = max_error_time_sec;
}

int main()
{
	string filePath_chest = "D:\\Github_Coding\\Cpp-Learning\\schoolwoker\\chest_hr.txt";
	string filePath_watch = "D:\\Github_Coding\\Cpp-Learning\\schoolwoker\\watch_hr.txt";
	Analysis analysis;
	vector<HRRecord> records;
	vector<int> chest = {};
	vector<int> watch = {};
	readfile(chest, watch, filePath_chest, filePath_watch);
	write(chest, watch, chest.size() < watch.size() ? chest.size() : watch.size());
	cleanData(all, records, analysis);
	//readCleanData(records);
	calculateMAE(records, analysis);
	calculateRMSE(records, analysis);
	calculateMedianError(records, analysis);
	bubblleSort(records);
	topFiveErrors(records);
	saveTopFiveErrors(records);
	countIN(records, analysis);
	savenums(records);
	
	MaxAbsErrorTimeSec(records, analysis);
	saveAnalysisResults(analysis,chest,watch,records,all);
	return 0;
}