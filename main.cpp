#include <iostream>
#include <string>
#include <limits>
#include <windows.h>
#include <ctime> // 时间库
#include "Library.h"
#include "Book.h"
#include "Magazine.h"
#include "EBook.h"
#include "Student.h"
#include "Teacher.h"
#include "UserManager.h"

using namespace std;

int getSafeInput()
{
  int input;
  while (!(cin >> input))
  {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "输入无效，请输入数字：";
  }
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  return input;
}

void displayMenu(string currentUserName)
{
  cout << "\n=====================================" << endl;
  cout << "    欢迎使用图书馆管理系统  " << endl;
  cout << "    当前登录用户: [" << currentUserName << "]" << endl;
  cout << "=====================================" << endl;
  cout << "  1. 查看所有图书资源" << endl;
  cout << "  2. 借阅资源 (输入ISBN)" << endl;
  cout << "  3. 归还资源 (输入ISBN)" << endl;
  cout << "  4. 查看我的借阅历史/罚款" << endl;
  cout << "  5. 切换登录账号" << endl;
  cout << "  6. 按价格从低到高排序" << endl;
  cout << "  7. 测试神器：模拟时间飞逝 (过了31天)" << endl; // 作弊选项
  cout << "  8. 缴纳罚款" << endl;                          // 新功能
  cout << "  [管理员] 9. 新书入库" << endl;
  cout << "  [管理员] 10. 删除图书" << endl;
  cout << "  [管理员] 11. 修改图书/资源信息" << endl;
  cout << "  12. 修改我的个人信息" << endl;
  cout << "  13. 按书名查询图书" << endl;
  cout << "  0. 退出系统" << endl;
  cout << "=====================================" << endl;
  cout << "请输入操作编号: ";
}

int main()
{
  SetConsoleOutputCP(65001); // 解决输出乱码
  SetConsoleCP(65001);       // 解决输入乱码

  Library myLibrary;
  // ================= 实验六核心：启动时读档 =================
  myLibrary.loadFromFile("data.txt");

  if (myLibrary.getResourceCount() == 0)
  {
    myLibrary.addResource(new Book("C++ Primer", "B001", "Addison-Wesley", 128.0, 3, "Stanley B. Lippman"));
    myLibrary.addResource(new Magazine("国家地理", "M001", "国家地理学会", 20.0, 5, 10));
    myLibrary.addResource(new EBook("算法导论", "E001", "MIT Press", 80.0, 2, "PDF"));
  }
  // ==========================================================

  // ================= 改造：初始化用户管理器 =================
  UserManager userMgr;
  userMgr.loadUsersFromFile("users.txt"); // 读档调用UserManager的loadUsersFromFile()函数
  User *currentUser = nullptr;
  // 登录拦截循环
  while (currentUser == nullptr)
  {
    system("cls");
    cout << "\n=== 欢迎使用图书馆系统 ===" << endl;
    cout << "  1. 登录" << endl;
    cout << "  2. 注册新用户" << endl;
    cout << "  0. 退出系统" << endl;
    cout << "请选择: ";

    int loginChoice = getSafeInput(); // 调用上文getSafeInput()函数获取用户输入
    if (loginChoice == 0)
      return 0;
    else if (loginChoice == 1)
    {
      currentUser = userMgr.loginUser(); // 调用UserManager的loginUser()函数登录
    }
    else if (loginChoice == 2)
    {
      userMgr.registerUser();
      cout << "\n按回车键继续...";
      cin.get();
    }
  }
  // ==========================================================

  // 用于模拟时间流逝的变量 (单位：天)
  int simulatedDays = 0;

  bool running = true;
  while (running)
  {
    system("cls");                       // 清屏
    displayMenu(currentUser->getName()); // 调用上文displayMenu()函数显示菜单

    int choice = getSafeInput();

    switch (choice)
    {
    case 1:
    {
      cout << "\n--- 当前馆藏资源 ---" << endl;
      myLibrary.displayAllResources(); // 调用library的displayAllResources()函数显示所有资源
      break;
    }
    case 2:
    {
      cout << "\n请输入要借阅资源的 ISBN: ";
      string isbn;
      getline(cin, isbn);
      LibraryResource *res = myLibrary.findResource(isbn); // 调用library的findResource()函数查找资源
      if (res != nullptr)
      {

        if (currentUser->borrowResource(res)) // 调用User的borrowResource()函数借阅资源
        {
          myLibrary.saveToFile("data.txt");
          userMgr.saveUsersToFile("users.txt");
        }
      }
      else
      {
        cout << ">>> 找不到 ISBN 为 " << isbn << " 的资源！" << endl;
      }
      break;
    }
    case 3:
    {
      cout << "\n请输入要归还资源的 ISBN: ";
      string isbn;
      getline(cin, isbn);
      LibraryResource *res = myLibrary.findResource(isbn); // 调用library的findResource()函数查找资源
      if (res != nullptr)
      {
        // 演示作弊逻辑：如果需要模拟时间，真实系统这里会直接读系统时间
        // 为了让 difftime 计算出多31天，我们可以在实际时间上加上模拟天数
        if (currentUser->returnResource(res)) // 调用User的returnResource()函数归还资源
        {
          myLibrary.saveToFile("data.txt");
          userMgr.saveUsersToFile("users.txt");
        }
      }
      else
      {
        cout << ">>> 找不到 ISBN 为 " << isbn << " 的资源！" << endl;
      }
      break;
    }
    case 4:
    {
      currentUser->displayHistory(); // 调用User的displayHistory()函数显示借阅历史
      break;
    }
    case 5:
    {
      cout << "\n请输入要切换的账号 ID: ";
      string targetId;
      getline(cin, targetId);
      User *newUser = userMgr.findUser(targetId); // 调用UserManager的findUser()函数查找用户
      if (newUser != nullptr)
      {
        currentUser = newUser;
        cout << "\n>>> 账号切换成功，欢迎 " << currentUser->getName() << "！" << endl;
      }
      else
      {
        cout << "\n>>> 切换失败：该 ID 不存在！" << endl;
      }
      break;
    }
    case 6:
    {
      myLibrary.sortResourcesByPrice(); // 调用library的sortResourcesByPrice()函数按价格排序
      myLibrary.displayAllResources();  // 调用library的displayAllResources()函数显示所有资源
      break;
    }
    case 7:
    {

      cout << "\n>>> 演示提示：为了测试逾期罚款，请手动将Windows系统时间向后调31天。" << endl;
      cout << ">>> 调完时间后，正常按3归还书籍，即可看到逾期罚款！" << endl;
      break;
    }
    case 8:
    {
      if (currentUser->getUnpaidFine() > 0) // 调用User的getUnpaidFine()函数获取未缴罚款
      {
        cout << "\n您当前欠款: " << currentUser->getUnpaidFine() << " 元，已成功缴纳！" << endl;
        currentUser->payFine();
      }
      else
      {
        cout << "\n您当前没有欠款。" << endl;
      }
      break;
    }
    case 9:
    {
      if (dynamic_cast<Teacher *>(currentUser) == nullptr) // 调用dynamic_cast判断当前用户是否为教师
      {
        cout << ">>> 权限不足：该操作仅限管理员（教师）使用！" << endl;
        break;
      }

      cout << "\n选择类型 (1.图书 2.杂志 3.电子书): ";
      int t = getSafeInput();
      string isbn, title, extra;
      double price;
      int stock;

      cout << "ISBN: ";
      getline(cin, isbn);
      cout << "书名: ";
      getline(cin, title);
      cout << "价格: ";
      cin >> price;
      cout << "库存: ";
      cin >> stock;
      cin.ignore(); // 清理回车，非常重要！
      string pub;
      cout << "出版社: ";
      getline(cin, pub);
      if (pub.empty())
        pub = "未知出版社";

      if (t == 1)
      {
        cout << "作者: ";
        getline(cin, extra);
        myLibrary.addResource(new Book(title, isbn, pub, price, stock, extra)); // 调用library的addResource()函数添加资源
      }
      else if (t == 2)
      {
        cout << "期号: ";
        getline(cin, extra);
        myLibrary.addResource(new Magazine(title, isbn, pub, price, stock, stoi(extra)));
      }
      else
      {
        cout << "格式: ";
        getline(cin, extra);
        myLibrary.addResource(new EBook(title, isbn, pub, price, stock, extra));
      }
      break;
    }
    case 10:
      if (dynamic_cast<Teacher *>(currentUser) == nullptr) // 调用dynamic_cast判断当前用户是否为教师
      {
        cout << ">>> 权限不足：该操作仅限管理员（教师）使用！" << endl;
        break;
      }

      {
        cout << "\n请输入要删除的 ISBN: ";
        string isbn;
        getline(cin, isbn);
        if (myLibrary.removeResource(isbn)) // 调用library的removeResource()函数删除资源
        {
          cout << ">>> 删除成功！\n";
        }
        else
        {
          cout << ">>> 删除失败，未找到该书。\n";
        }
        break;
      }
    case 11:
      if (dynamic_cast<Teacher *>(currentUser) == nullptr) // 调用dynamic_cast判断当前用户是否为教师
      {
        cout << ">>> 权限不足：该操作仅限管理员（教师）使用！" << endl;
        break;
      }

      {
        cout << "\n请输入要修改的 ISBN: ";
        string isbn;
        getline(cin, isbn);
        if (!myLibrary.modifyResource(isbn)) // 调用library的modifyResource()函数修改资源
          cout << ">>> 修改未完成（资源不存在或选项无效）" << endl;

        break;
      };
    case 12:
    {
      cout << "\n--- 修改个人信息 ---" << endl;
      currentUser->displayInfo(); // 调用User的displayInfo()函数显示个人信息
      cout << "1. 修改姓名   2. 修改专业/院系" << endl;
      cout << "请选择: ";
      int sub = getSafeInput();
      if (sub == 1)
      {
        cout << "新姓名: ";
        string n;
        getline(cin, n);
        if (!n.empty())
          currentUser->setName(n); // 调用User的setName()函数修改姓名
      }
      else if (sub == 2)
      {
        if (Student *s = dynamic_cast<Student *>(currentUser))
        {
          cout << "新专业: ";
          string m;
          getline(cin, m);
          if (!m.empty())
            s->setMajor(m); // 调用Student的setMajor()函数修改专业
        }
        else if (Teacher *t = dynamic_cast<Teacher *>(currentUser))
        {
          cout << "新院系: ";
          string d;
          getline(cin, d);
          if (!d.empty())
            t->setDepartment(d); // 调用Teacher的setDepartment()函数修改院系
        }
      }
      cout << ">>> 修改成功，当前信息如下：" << endl;
      currentUser->displayInfo();
      break;
    }
    case 13:
    {
      cout << "\n请输入书名关键字: ";
      string kw;
      getline(cin, kw);
      myLibrary.searchByTitle(kw); // 调用library的searchByTitle()函数按书名查询资源
      break;
    }

    case 0:
    {
      running = false;
      cout << "\n>>> 正在退出系统..." << endl;
      break;
    }
    default:
    {
      cout << "\n>>> 无效的选项，请重新输入！" << endl;
      break;
    }
    }
    if (running)
    {
      cout << "\n按回车键继续...";
      cin.get();
    }
  }
  myLibrary.saveToFile("data.txt");
  userMgr.saveUsersToFile("users.txt");
  return 0;
}