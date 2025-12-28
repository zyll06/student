#include "StudentManager.h"
#include <iostream>
#include <iomanip>
using namespace std; // 使用标准命名空间

// 查找学生
Student* StudentManager::findStudent(string studentId){
    for(int i = 0; i < studentCount; i++){
        if(students[i].getStudentId() == studentId){
            return &students[i]; // 返回找到的学生地址
        }
    }
    return NULL; // 未找到返回空指针
}

// 检查学号是否已存在
bool StudentManager::isStudentIdExists(string studentId){
    for(int i = 0; i < studentCount; i++){
        if(students[i].getStudentId() == studentId){
            return true; // 找到相同学号
        }
    }
    return false; // 未找到
}

// 添加学生到管理系统
bool StudentManager::addStudent(Student student){
    // 检查学生数组是否已满
    if(studentCount >= 100){
        cout<<"错误：学生数量已达上限！"<<endl;
        return false;
    }
    // 检查学号是否已存在
    if(isStudentIdExists(student.getStudentId())){
        cout<<"错误：学号 "<<student.getStudentId()<<" 已存在！"<<endl;
        return false;
    }
    // 添加学生到数组中
    students[studentCount] = student;
    studentCount++; // 学生数量加1
    cout<<"学生 "<<student.getName()<<" 添加成功！"<<endl;
    return true;
}

// 删除指定学号的学生
bool StudentManager::deleteStudent(string studentId){
    // 查找要删除的学生
    int deleteIndex = -1; // 记录要删除的学生索引
    for(int i = 0; i < studentCount; i++){
        if(students[i].getStudentId() == studentId){
            deleteIndex = i;
            break;
        }
    }
    if(deleteIndex == -1){
        cout<<"未找到学号为 "<<studentId<<" 的学生！"<<endl;
        return false;
    }
    for(int i = deleteIndex; i < studentCount - 1; i++){
        students[i] = students[i + 1];
    }

    studentCount--; // 学生数量减1
    cout<<"学号 "<<studentId<<" 的学生已删除！"<<endl;
    return true;
}

// 更新学生信息
bool StudentManager::updateStudent(string studentId, Student updatedStudent){
    Student* student = findStudent(studentId);
    if(student != NULL){
        // 更新学生信息
        student->setName(updatedStudent.getName());
        student->setClassName(updatedStudent.getClassName());
        // 先清空原有成绩，再添加新成绩
        student->clearScores();
        // 复制成绩数据
        for(int i = 0; i < updatedStudent.getScoreCount(); i++){
            student->addScore(updatedStudent.getScores()[i]);
        }
        cout<<"学生信息更新成功！"<<endl;
        return true;
    }
    else{
        cout<<"未找到学号为 "<<studentId<<" 的学生！"<<endl;
        return false;
    }
}


// 显示所有学生信息
void StudentManager::displayAllStudents(){
    if(studentCount == 0){
        cout<<"暂无学生信息！"<<endl;
        return;
    }

    cout<<"\n======= 所有学生信息 ======="<<endl;
    cout<<"总人数: "<< studentCount<<endl;
    cout<<"============================="<<endl;

    for(int i = 0; i < studentCount; i++){
        students[i].display();
    }
}

// 计算指定班级的平均分
double StudentManager::getClassAverage(string className){
    if(studentCount == 0)
        return 0.0;
    double total = 0.0;
    int count = 0;
    for (int i = 0; i < studentCount; i++){
        if(students[i].getClassName() == className){
            total += students[i].getAverageScore();
            count++;
        }
    }

    return count > 0 ? total / count : 0.0;
}

// 计算全校平均分
double StudentManager::getTotalAverage(){
    if(studentCount == 0)
        return 0.0;
    double total = 0.0;
    for(int i = 0; i < studentCount; i++){
        total += students[i].getAverageScore();
    }
    return total / studentCount;
}

// 按学号排序（使用简单的冒泡排序）
void StudentManager::sortByStudentId(){
    for(int i = 0; i < studentCount - 1; i++){
        for(int j = 0; j < studentCount - 1 - i; j++){
            if(students[j].getStudentId() > students[j + 1].getStudentId()){
                // 交换两个学生
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
    cout<<"已按学号升序排序！"<<endl;
}

// 生成简单报表
void StudentManager::generateSimpleReport(){
    cout<<"\n======= 统计报表 ======="<<endl;

    if(studentCount == 0){
        cout<<"暂无数据统计！"<<endl;
        return;
    }

    // 找出最高分和最低分学生
    double maxScore = students[0].getAverageScore();
    double minScore = students[0].getAverageScore();
    int maxIndex = 0, minIndex = 0;

    for(int i = 1; i < studentCount; i++){
        if(students[i].getAverageScore() > maxScore){
            maxScore = students[i].getAverageScore();
            maxIndex = i;
        }
        if(students[i].getAverageScore() < minScore){
            minScore = students[i].getAverageScore();
            minIndex = i;
        }
    }

    cout<<"总学生数: "<<studentCount<<endl;
    cout<<"全校平均分: "<<fixed<<setprecision(2)<<getTotalAverage()<<endl;
    cout<<"最高分学生: " << students[maxIndex].getName()
        <<" ("<<students[maxIndex].getStudentId()
        <<"), 平均分: "<<fixed << setprecision(2)<<maxScore<<endl;
    cout<<"最低分学生: "<<students[minIndex].getName()
        <<" ("<<students[minIndex].getStudentId()
        <<"), 平均分: "<<fixed<<setprecision(2)<<minScore << endl;

    cout<<"========================"<<endl;
}
