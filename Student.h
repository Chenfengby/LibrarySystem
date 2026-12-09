#ifndef STUDENT_H
#define STUDENT_H
#include "User.h"
class Student : public User
{
private:
  string major;

public:
  // 学生上限5本，借阅30天
  Student(string n, string id, string m);
  void displayInfo() const override;
  int getMaxLimit() const override;
  void setMajor(const string &m) { major = m; }
  string getMajor() const { return major; }
};
#endif