#include "Teacher.h"
#include <iostream>
Teacher::Teacher(string n, string id, string dept)
    : User(n, id, 10, 60) // 传参：最大10本，60天
{
  department = dept;
}

void Teacher::displayInfo() const
{
  cout << "[教师] 姓名: " << name << " | 工号: " << userId
       << " | 院系: " << department
       << " | 已借: " << currentBorrowCount << "/" << maxBorrowCount << " 本" << endl;
}
int Teacher::getMaxLimit() const { return maxBorrowCount; }