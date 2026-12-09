// Teacher.h
#ifndef TEACHER_H
#define TEACHER_H
#include "User.h"
class Teacher : public User
{
private:
  string department;

public:
  // 教师上限10本，借阅60天
  Teacher(string n, string id, string dept);
  void displayInfo() const override;
  int getMaxLimit() const override;
  void setDepartment(const string &d) { department = d; }
  string getDepartment() const { return department; }
};
#endif