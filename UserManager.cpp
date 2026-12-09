#include "UserManager.h"
#include "Student.h"
#include "Teacher.h"
#include <iostream>
#include <fstream> //用于文件读写
#include <sstream> //用于字符串流解析

using namespace std;

UserManager::UserManager() {}
UserManager::~UserManager()
{
  for (User *u : users)
    delete u;
  users.clear();
}

User *UserManager::findUser(const string &id) // 查找用户
{
  for (User *u : users)
  {
    if (u->getUserId() == id)
      return u;
  }
  return nullptr;
}

void UserManager::registerUser() // 终端交互：注册
{
  cout << "\n--- 注册新用户 ---" << endl;
  cout << "1. 学生  2. 教师" << endl;
  cout << "请选择身份: ";
  int type;
  cin >> type;

  string id, name, extra;
  cout << "请输入 ID(学号/工号): ";
  cin >> id;
  if (findUser(id) != nullptr) // 调用上文findUers，检查是否已存在
  {
    cout << ">>> 注册失败：该 ID 已存在！" << endl;
    return;
  }
  cout << "请输入 姓名: ";
  cin >> name;

  if (type == 1)
  {
    cout << "请输入 专业: ";
    cin >> extra;
    users.push_back(new Student(name, id, extra));
  }
  else
  {
    cout << "请输入 院系: ";
    cin >> extra;
    users.push_back(new Teacher(name, id, extra));
  }
  cout << ">>> 注册成功！请使用新账号登录。" << endl;
}

User *UserManager::loginUser() // 终端交互：登录，返回登录成功的用户指针
{
  cout << "\n--- 用户登录 ---" << endl;
  cout << "请输入 ID: ";
  string id;
  cin >> id;
  User *u = findUser(id);
  if (u != nullptr)
  {
    cout << ">>> 登录成功！欢迎 " << u->getName() << endl;
    return u;
  }
  else
  {
    cout << ">>> 登录失败：用户不存在。" << endl;
    return nullptr;
  }
}

// ====================================================
// 以下是新增的：用户数据保存与加载功能
// ====================================================

void UserManager::saveUsersToFile(const string &filename) const // 终端交互：保存用户数据
{
  ofstream outFile(filename);
  if (!outFile.is_open())
    return;

  // // 格式：类型|ID|姓名|未缴罚款|借阅历史|专业(院系)
  for (User *u : users) // 遍历所有用户
  {
    // 动态判断是多态中的哪一个具体类型
    Student *s = dynamic_cast<Student *>(u);
    string type = (s != nullptr) ? "Student" : "Teacher";

    outFile << type << "|"
            << u->getUserId() << "|"
            << u->getName() << "|"
            << u->getUnpaidFine() << "|"
            << u->getHistoryString() << "|";

    // 第 6 列：专业 / 院系
    if (s != nullptr)
      outFile << s->getMajor();
    else
      outFile << dynamic_cast<Teacher *>(u)->getDepartment();
    outFile << endl;
  }
  outFile.close();
  cout << ">>> 用户数据已成功保存至 " << filename << endl;
}

void UserManager::loadUsersFromFile(const string &filename) // 终端交互：加载用户数据
{
  ifstream inFile(filename);
  if (!inFile.is_open())
    return; // 文件不存在说明第一次运行，直接返回

  // 先清空当前内存里的旧用户，防止重复加载
  for (User *u : users)
    delete u;
  users.clear();

  string line;
  while (getline(inFile, line))
  {
    if (line.empty())
      continue;

    stringstream ss(line);
    string type, id, name, fineStr, historyStr, extra;

    getline(ss, type, '|');
    getline(ss, id, '|');
    getline(ss, name, '|');
    getline(ss, fineStr, '|');
    getline(ss, historyStr, '|');
    getline(ss, extra, '|');

    User *u = nullptr; // 根据类型动态 new 具体对象
    if (type == "Student")
      u = new Student(name, id, extra.empty() ? "默认专业" : extra);
    else if (type == "Teacher")
      u = new Teacher(name, id, extra.empty() ? "默认院系" : extra);

    if (u != nullptr)
    {
      if (!fineStr.empty())
        u->setFine(stod(fineStr)); // 恢复罚款
      if (!historyStr.empty())
        u->parseHistoryString(historyStr); // 恢复借阅历史
      users.push_back(u);
    }
  }
  inFile.close();
  cout << ">>> 用户数据已从 " << filename << " 成功加载！" << endl;
}