#ifndef STUDENT_H_INCLUDED
#define STUDENT_H_INCLUDED
#include <string>
using namespace std; // 使用标准命名空间，让代码更简单

// 学生类定义
class Student{
private:
    string studentId;    // 学号
    string name;         // 姓名
    string className;    // 班级
    double scores[10];   // 各科成绩数组，最多10科
    int scoreCount;      // 成绩数量

public:
    // 构造函数
    Student(){ // 默认构造函数
        scoreCount = 0; // 初始化成绩数量为0
    }
    Student(string id, string n, string cls); // 有参构造函数

    // 获取学生信息的函数
    string getStudentId(){
        return studentId;
    }
    string getName(){
        return name;
    }
    string getClassName(){
        return className;
    }
    double* getScores(){
        return scores;
    }
    int getScoreCount(){
        return scoreCount;
    }

    // 设置学生信息的函数
    void setStudentId(string id){
        studentId = id;
    }
    void setName(string n){
        name = n;
    }
    void setClassName(string cls){
        className = cls;
    }

    // 成绩管理函数
    bool addScore(double score); // 添加成绩
    void clearScores(){
        scoreCount = 0;
    } // 清空成绩

    // 计算平均分
    double getAverageScore();

    // 显示学生信息
    void display();
};

#endif
