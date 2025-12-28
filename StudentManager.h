#ifndef STUDENTMANAGER_H_INCLUDED
#define STUDENTMANAGER_H_INCLUDED
#include "Student.h"
using namespace std; // 使用标准命名空间

// 学生管理类
class StudentManager{
private:
    Student students[100]; // 存储学生的数组，最多100个学生
    int studentCount;      // 当前学生数量

public:
    // 构造函数
    StudentManager(){
        studentCount = 0; // 初始化学生数量为0
    }

    // 学生信息的增删改查功能
    bool addStudent(Student student);                    // 添加学生
    bool deleteStudent(string studentId);                // 删除学生
    bool updateStudent(string studentId, Student updatedStudent); // 更新学生信息
    Student* findStudent(string studentId);              // 查找学生

    // 获取学生数量
    int getStudentCount(){
        return studentCount;
    }

    // 检查学号是否已存在
    bool isStudentIdExists(string studentId);

    // 显示所有学生信息
    void displayAllStudents();

    // 成绩统计功能
    double getClassAverage(string className); // 计算班级平均分
    double getTotalAverage();                  // 计算全校平均分

    // 简单的排序功能（只按学号排序）
    void sortByStudentId();

    // 生成简单报表
    void generateSimpleReport();
};

#endif
