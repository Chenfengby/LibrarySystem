#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <ctime> // 引入时间库
#include "LibraryResource.h"

using namespace std;

// 定义借阅记录结构体（包含时间和是否已还）
struct BorrowRecord
{
  string isbn;
  time_t borrowTime; // 借出的时间戳
};

class User
{
protected:
  string name;
  string userId;
  int maxBorrowCount;
  int currentBorrowCount;
  vector<BorrowRecord> borrowedHistory; // 改用结构体，一叠借阅卡

  int maxBorrowDays; // 最大借阅天数
  double unpaidFine; // 未交罚款总额

public:
  User(string n, string id, int maxCount, int maxDays);
  virtual ~User();
  string getName() const { return name; } // 用于显示欢迎信息
  void setName(const string &n) { name = n; }
  string getUserId() const;
  bool borrowResource(LibraryResource *res);
  bool returnResource(LibraryResource *res);
  void displayHistory() const;

  // 获取当前欠款
  double getUnpaidFine() const { return unpaidFine; }
  // 交罚款功能
  void payFine() { unpaidFine = 0.0; }
  double getFine() const { return unpaidFine; }
  void setFine(double f) { unpaidFine = f; }
  string getHistoryString() const;
  void parseHistoryString(const string &str);

  virtual void displayInfo() const = 0; // 显示用户信息，纯虚函数
  virtual int getMaxLimit() const = 0;  // 获取最大借阅数量，纯虚函数
};

#endif