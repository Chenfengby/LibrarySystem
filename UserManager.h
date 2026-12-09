#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <vector>
#include <string>
#include "User.h"

class UserManager
{
private:
  std::vector<User *> users;

public:
  UserManager();
  ~UserManager();
  void saveUsersToFile(const string &filename) const;
  void loadUsersFromFile(const string &filename);
  User *findUser(const std::string &id);
  void registerUser(); // 终端交互：注册
  User *loginUser();   // 终端交互：登录，返回登录成功的用户指针
};

#endif