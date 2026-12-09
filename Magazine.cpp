// Magazine.cpp
#include "Magazine.h"
Magazine::Magazine(string t, string i, string p, double pr, int total, int issue)
    : LibraryResource(t, i, p, pr, total) { issueNo = issue; }
void Magazine::showInfo() const
{
    cout << "【杂志】《" << title << "》 期号: " << issueNo
         << " | ISBN: " << isbn << " | 出版社: " << publisher
         << " | 价格: " << price << "元 | 库存: " << availableCount << "/" << totalCount << endl;
}