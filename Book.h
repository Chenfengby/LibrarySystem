// Book.h
#ifndef BOOK_H
#define BOOK_H
#include "LibraryResource.h"
class Book : public LibraryResource
{
private:
  string author;

public:
  Book(string t, string i, string p, double pr, int total, string a); // 初始化列表，构造函数
  void showInfo() const override;

  string getType() const override { return "Book"; }
  string getAuthor() const { return author; }     // 读取作者
  void setAuthor(const string &a) { author = a; } // 修改作者
};
#endif