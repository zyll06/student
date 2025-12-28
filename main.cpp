#include "StudentManager.h"
#include <iostream>
#include <string>
using namespace std; // 使用标准命名空间
void clearInputBuffer(){
    cin.clear();
    cin.ignore(1000, '\n'); // 忽略最多1000个字符直到遇到换行符
}
// 显示主菜单
void displayMenu(){
    cout<<"\n======= 学生成绩管理系统 =======" << endl;
    cout<<"1. 添加学生"<<endl;
    cout<<"2. 删除学生"<<endl;
    cout<<"3. 修改学生信息"<<endl;
    cout<<"4. 查找学生"<<endl;
    cout<<"5. 显示所有学生"<<endl;
    cout<<"6. 按学号排序"<<endl;
    cout<<"7. 统计信息"<<endl;
    cout<<"0. 退出系统"<<endl;
    cout<<"============================="<<endl;
    cout<<"请选择功能 (0-7): ";
}

// 添加学生功能
void addStudent(StudentManager& manager){
    string studentId, name, className;
    double score;
    int scoreCount;

    cout<<"\n------- 添加学生 -------"<<endl;
    cout<<"请输入学号: ";
    cin>>studentId;

    cout<<"请输入姓名: ";
    cin>>name;

    cout<<"请输入班级: ";
    cin>>className;

    cout<<"请输入成绩数量: ";
    cin>>scoreCount;

    Student student(studentId, name, className);

    // 输入各科成绩
    for (int i = 0; i < scoreCount; i++){
        cout<<"请输入第 "<< (i + 1)<<" 科成绩: ";
        cin>>score;
        if (!student.addScore(score)){
            cout<<"成绩数量超过限制！"<<endl;
            break;
        }
    }

    manager.addStudent(student);
}

// 删除学生功能
void deleteStudent(StudentManager& manager){
    string studentId;

    cout<<"\n------- 删除学生 -------"<<endl;
    cout<<"请输入要删除的学生学号: ";
    cin>>studentId;

    manager.deleteStudent(studentId);
}

// 修改学生信息功能
void updateStudent(StudentManager& manager){
    string studentId, name, className;
    double score;
    int scoreCount;

    cout<<"\n------- 修改学生信息 -------" << endl;
    cout<<"请输入要修改的学生学号: ";
    cin>>studentId;

    // 先查找学生是否存在
    Student* student = manager.findStudent(studentId);
    if (student == NULL) {
        cout<<"未找到该学号的学生！"<<endl;
        return;
    }

    // 显示原学生信息
    cout<<"\n原学生信息:"<<endl;
    student->display();

    cout<<"请输入新的姓名: ";
    cin>>name;

    cout<<"请输入新的班级: ";
    cin>>className;

    cout<<"请输入新的成绩数量: ";
    cin>>scoreCount;

    Student updatedStudent(studentId, name, className);

    // 输入新的各科成绩
    for (int i = 0; i < scoreCount; i++){
        cout<<"请输入第 "<<(i + 1)<<" 科成绩: ";
        cin>>score;
        if (!updatedStudent.addScore(score)){
            cout<<"成绩数量超过限制！"<<endl;
            break;
        }
    }

    manager.updateStudent(studentId, updatedStudent);
}

// 查找学生功能
void findStudent(StudentManager& manager){
    string studentId;

    cout<<"\n------- 查找学生 -------"<<endl;
    cout<<"请输入要查找的学生学号: ";
    cin>>studentId;

    Student* student = manager.findStudent(studentId);
    if(student != NULL){
        cout<<"\n找到学生信息:"<<endl;
        student->display();
    }
    else{
        cout<<"未找到学号为 "<<studentId<<" 的学生！"<<endl;
    }
}

// 主函数
int main(){
    StudentManager manager; // 创建学生管理器
    int choice;

    cout<<"欢迎使用学生成绩管理系统！"<<endl;

    // 主循环
    while(true){
        displayMenu();
        cin>>choice;

        switch(choice){
            case 1:
                addStudent(manager);
                break;
            case 2:
                deleteStudent(manager);
                break;
            case 3:
                updateStudent(manager);
                break;
            case 4:
                findStudent(manager);
                break;
            case 5:
                manager.displayAllStudents();
                break;
            case 6:
                manager.sortByStudentId();
                manager.displayAllStudents();
                break;
            case 7:
                manager.generateSimpleReport();
                break;
            case 0:
                cout<<"感谢使用学生成绩管理系统，再见！"<<endl;
                return 0;
            default:
                cout<<"无效选择，请输入 0-7 之间的数字！"<<endl;
        }

        // 暂停，等待用户按回车继续
        cout<<"\n按回车键继续...";
        clearInputBuffer();
        cin.get();
    }

    return 0;
}
