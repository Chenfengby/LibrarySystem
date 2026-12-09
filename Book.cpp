// Book.cpp
#include "Book.h"
Book::Book(string t, string i, string p, double pr, int total, string a)
    : LibraryResource(t, i, p, pr, total) { author = a; }
// 初始化列表
void Book::showInfo() const
{
    cout << "【一般图书】《" << title << "》 作者: " << author
         << " | ISBN: " << isbn << " | 出版社: " << publisher
         << " | 价格: " << price << "元 | 库存: " << availableCount << "/" << totalCount << endl;
}