#ifndef LIBRARYRESOURCE_H
#define LIBRARYRESOURCE_H

#include <string>
#include <iostream>

using namespace std;

class LibraryResource
{
protected:
  string title;
  string isbn;
  string publisher;
  double price;
  // --- 改造：库存属性 ---
  int totalCount;
  int availableCount;

public:
  LibraryResource(string t, string i, string p, double pr, int total);
  virtual ~LibraryResource(); // 虚析构函数，确保派生类对象被正确销毁

  string getIsbn() const;
  string getTitle() const;
  double getPrice() const;
  string getPublisher() const { return publisher; }

  void setTitle(const string &t) { title = t; }
  void setPublisher(const string &p) { publisher = p; }
  void setPrice(double pr) { price = pr; }
  void setTotalCount(int t) // 解决"增减数量"
  {
    int borrowed = totalCount - availableCount; // 先记住借出去的册数
    totalCount = t;
    availableCount = (t - borrowed > 0) ? t - borrowed : 0;
  }

  // --- 库存操作接口 ---
  bool isAvailable() const { return availableCount > 0; }
  int getAvailableCount() const { return availableCount; }
  int getTotalCount() const { return totalCount; }
  void reduceStock()
  {
    if (availableCount > 0)
      availableCount--;
  }
  // 借出时库存-1
  void addStock()
  {
    if (availableCount < totalCount)
      availableCount++;
  }
  // 归还时库存+1
  virtual void showInfo() const = 0; // 显示资源信息，纯虚函数
  // 获取当前资源的类型名称（用于文件保存和读取）
  virtual string getType() const = 0;
};

#endif