#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include <string>
#include "LibraryResource.h"

class Library
{
private:
  // 使用 vector 容器替代原有的固定数组
  std::vector<LibraryResource *> resources;

public:
  Library();
  ~Library(); // 析构函数依然必须保留，用来释放 new 出来的内存
  int getResourceCount() const { return resources.size(); }
  bool removeResource(const string &isbn);
  bool addResource(LibraryResource *res);
  void displayAllResources() const;
  LibraryResource *findResource(const std::string &isbn) const;
  bool modifyResource(const string &isbn);
  void searchByTitle(const string &keyword) const;

  // 按价格从低到高排序
  void sortResourcesByPrice();
  void saveToFile(const string &filename) const;
  void loadFromFile(const string &filename);
};

#endif