#include "Student.h"
#include <iostream>
#include <iomanip> // 用于格式化输出
using namespace std;

// 学生类的构造函数实现
Student::Student(string id, string n, string cls){
    studentId = id;  // 设置学号
    name = n;        // 设置姓名
    className = cls; // 设置班级
    scoreCount = 0;  // 初始化成绩数量为0
}

// 添加成绩到成绩数组
bool Student::addScore(double score){
    if(scoreCount < 10){ // 检查成绩数组是否已满
        scores[scoreCount] = score; // 添加成绩
        scoreCount++; // 成绩数量加1
        return true; // 添加成功
    }
    return false; // 添加失败，数组已满
}

// 计算学生的平均分
double Student::getAverageScore(){
    if(scoreCount == 0) // 如果没有成绩，返回0
        return 0.0;

    // 计算成绩总和
    double sum = 0.0;
    for(int i = 0;i < scoreCount;i++){
        sum += scores[i]; // 累加每科成绩
    }
    return sum / scoreCount; // 返回平均值
}

// 显示学生的完整信息
void Student::display(){
    cout<<"学号: "<<studentId<<endl;
    cout<<"姓名: "<<name<<endl;
    cout<<"班级: "<<className<<endl;

    // 显示各科成绩
    if (scoreCount == 0){
        cout<<"成绩: 暂无成绩"<<endl;
    } else{
        cout<<"成绩: ";
        for(int i = 0;i < scoreCount;i++){
            cout<<fixed<<setprecision(1)<<scores[i]; // 保留1位小数
            if(i < scoreCount - 1){
                cout<<", "; // 成绩之间用逗号分隔
            }
        }
        cout<<endl;

        // 显示平均分
        cout<< "平均分: "<<fixed<<setprecision(2)<<getAverageScore()<<endl;
    }
    cout<<"-------------------------"<<endl;
}
