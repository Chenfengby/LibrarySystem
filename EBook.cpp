// EBook.cpp
#include "EBook.h"
EBook::EBook(string t, string i, string p, double pr, int total, string format)
    : LibraryResource(t, i, p, pr, total) { fileFormat = format; }
void EBook::showInfo() const
{
    cout << "【电子资源】《" << title << "》 格式: " << fileFormat
         << " | ISBN: " << isbn << " | 出版社: " << publisher
         << " | 价格: " << price << "元 | 库存: " << availableCount << "/" << totalCount << endl;
}