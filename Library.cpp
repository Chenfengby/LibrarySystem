#include "Library.h"
#include <iostream>
#include <algorithm> // 引入算法库，用于 sort 排序
#include <fstream>
#include <sstream>
#include "Book.h"
#include "Magazine.h"
#include "EBook.h"
using namespace std;

Library::Library()
{
  // vector 不需要初始化数量，它会自动管理
}

// 析构函数：释放所有指针
Library::~Library()
{
  // 使用范围 for 循环遍历 vector 释放内存
  for (LibraryResource *res : resources)
  {
    delete res;
  }
  resources.clear(); // 清空容器
  cout << "[系统提示] 图书馆关闭，所有资源内存已安全释放。" << endl;
}

// 添加资源
bool Library::addResource(LibraryResource *res)
{
  if (res == nullptr)
  {
    return false;
  }
  // 不再需要判断 [10] 的上限，直接 push_back 放入末尾
  resources.push_back(res);
  cout << "成功入库资源：" << res->getTitle() << endl;
  return true;
}

// 遍历显示
void Library::displayAllResources() const
{
  cout << "\n========= 图书馆资源列表 =========" << endl;
  if (resources.empty())
  {
    cout << "当前无资源。" << endl;
    return;
  }

  // 使用范围 for 循环遍历 vector
  for (LibraryResource *res : resources)
  {
    res->showInfo(); // 多态调用
  }
  cout << "==================================" << endl;
}

// 查找资源
LibraryResource *Library::findResource(const std::string &isbn) const
{
  for (LibraryResource *res : resources)
  {
    if (res->getIsbn() == isbn)
    {
      return res;
    }
  }
  return nullptr;
}

// ====== 新增：按价格排序 ======
void Library::sortResourcesByPrice()
{
  // 使用 STL 的 sort 算法和 Lambda 表达式进行比较
  sort(resources.begin(), resources.end(), [](LibraryResource *a, LibraryResource *b)
       {
        // 调用基类的 getPrice() 方法进行比较
        return a->getPrice() < b->getPrice(); });
  cout << ">>> 资源已按价格从低到高排序完成！" << endl;
}
// ====== 实验六新增：保存数据到文件 ======
// 存档
void Library::saveToFile(const string &filename) const
{
  ofstream outFile(filename);
  if (!outFile.is_open())
  {
    cout << ">>> 文件打开失败，无法保存！" << endl;
    return;
  }

  // 格式设定：类型|ISBN|书名|价格|总库存|可借库存|特有属性
  for (LibraryResource *res : resources)
  {
    outFile << res->getType() << "|"
            << res->getIsbn() << "|"
            << res->getTitle() << "|"
            << res->getPrice() << "|"
            << res->getTotalCount() << "|"
            << res->getAvailableCount() << "|";

    // 利用多态向下转型，获取特有属性
    if (res->getType() == "Book")
    {
      Book *b = dynamic_cast<Book *>(res); // 向下转型为 Book
      outFile << b->getAuthor();           // 获取作者
    }
    else if (res->getType() == "Magazine")
    {
      Magazine *m = dynamic_cast<Magazine *>(res);
      outFile << m->getIssueNo();
    }
    else if (res->getType() == "EBook")
    {
      EBook *e = dynamic_cast<EBook *>(res);
      outFile << e->getFileFormat();
    }
    outFile << "|" << res->getPublisher() << endl;
  }
  outFile.close();
  cout << ">>> 馆藏数据已成功保存至 " << filename << endl;
}

// ====== 实验六新增：从文件加载数据 ======
// 启动时存档
void Library::loadFromFile(const string &filename)
{
  ifstream inFile(filename);
  if (!inFile.is_open())
  {
    // 如果文件不存在，说明是第一次运行，直接返回即可
    return;
  }

  // 先清空当前内存里的旧数据，防止重复加载
  for (LibraryResource *res : resources)
  {
    delete res;
  }
  resources.clear();

  string line;
  while (getline(inFile, line))
  {
    if (line.empty())
      continue;

    stringstream ss(line);
    string type, isbn, title, priceStr, totalStr, availStr, extra, pubStr;

    // 按 '|' 分割读取
    getline(ss, type, '|');
    getline(ss, isbn, '|');
    getline(ss, title, '|');
    getline(ss, priceStr, '|');
    getline(ss, totalStr, '|');
    getline(ss, availStr, '|');
    getline(ss, extra, '|');
    getline(ss, pubStr, '|');
    string pub = pubStr.empty() ? "未知出版社" : pubStr;

    double price = stod(priceStr);
    int total = stoi(totalStr);
    int avail = stoi(availStr);

    // 根据类型动态 new 具体对象（出版社从文件第 8 列读取）
    LibraryResource *res = nullptr; // 先初始化为 nullptr，避免野指针
    if (type == "Book")
    {
      res = new Book(title, isbn, pub, price, total, extra); // 调用 Book 构造函数
    }
    else if (type == "Magazine")
    {
      res = new Magazine(title, isbn, pub, price, total, stoi(extra)); // 调用 Magazine 构造函数
    }
    else if (type == "EBook")
    {
      res = new EBook(title, isbn, pub, price, total, extra);
    }

    if (res != nullptr)
    {
      // 恢复库存状态：如果文件里记录已经借出去几本，需要扣除库存
      int borrowedCount = total - avail;
      for (int i = 0; i < borrowedCount; i++)
      {
        res->reduceStock();
      }
      resources.push_back(res);
    }
  }
  inFile.close();
  cout << ">>> 馆藏数据已从 " << filename << " 成功加载！" << endl;
}
// 删除资源
bool Library::removeResource(const string &isbn)
{
  for (auto it = resources.begin(); it != resources.end(); ++it)
  {
    if ((*it)->getIsbn() == isbn)
    {
      delete *it;          // 释放内存
      resources.erase(it); // 从 vector 中移除
      return true;
    }
  }
  return false;
}
// ====== 修改资源信息 ======
bool Library::modifyResource(const string &isbn)
{
  LibraryResource *res = findResource(isbn); // 调用 findResource 查找资源
  if (res == nullptr)
    return false;

  cout << "\n--- 当前信息 ---";
  res->showInfo();
  cout << "1.书名 2.出版社 3.价格 4.库存总数 5.特有属性\n请选择: ";
  int c;
  cin >> c;
  cin.ignore(1000, '\n');

  if (c == 1)
  {
    string s;
    cout << "新书名: ";
    getline(cin, s);
    res->setTitle(s);
  }
  else if (c == 2)
  {
    string s;
    cout << "新出版社: ";
    getline(cin, s);
    res->setPublisher(s);
  }
  else if (c == 3)
  {
    double d;
    cout << "新价格: ";
    cin >> d;
    cin.ignore(1000, '\n');
    res->setPrice(d);
  }
  else if (c == 4)
  {
    int n;
    cout << "新库存总数: ";
    cin >> n;
    cin.ignore(1000, '\n');
    res->setTotalCount(n);
  }
  else if (c == 5)
  {
    if (res->getType() == "Book")
    {
      string a;
      cout << "新作者: ";
      getline(cin, a);
      dynamic_cast<Book *>(res)->setAuthor(a);
    }
    else if (res->getType() == "Magazine")
    {
      int n;
      cout << "新期号: ";
      cin >> n;
      cin.ignore(1000, '\n');
      dynamic_cast<Magazine *>(res)->setIssueNo(n);
    }
    else
    {
      string f;
      cout << "新格式: ";
      getline(cin, f);
      dynamic_cast<EBook *>(res)->setFileFormat(f);
    }
  }
  else
  {
    cout << ">>> 无效选择！" << endl;
    return false;
  }

  cout << ">>> 修改成功，现在: ";
  res->showInfo();
  return true;
}
// ====== 按书名模糊查询 ======
void Library::searchByTitle(const string &keyword) const
{
  cout << "\n===== 查询结果（关键字：" << keyword << "）=====" << endl;
  int found = 0;
  for (LibraryResource *res : resources) // 遍历所有资源
  {
    if (res->getTitle().find(keyword) != string::npos) // 包含即命中
    {
      res->showInfo();
      found++;
    }
  }
  if (found == 0)
    cout << "未找到书名包含「" << keyword << "」的资源。" << endl;
  else
    cout << "共找到 " << found << " 条匹配资源。" << endl;
}
