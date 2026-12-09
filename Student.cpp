// Student.cpp
#include "Student.h"
#include <iostream>
Student::Student(string n, string id, string m)
    : User(n, id, 5, 30) // 传参：最大5本，30天
{
  major = m;
}

void Student::displayInfo() const
{
  cout << "[学生] 姓名: " << name << " | 学号: " << userId
       << " | 专业: " << major
       << " | 已借: " << currentBorrowCount << "/" << maxBorrowCount << " 本" << endl;
}
int Student::getMaxLimit() const { return maxBorrowCount; }