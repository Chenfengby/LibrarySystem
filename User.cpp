#include "User.h"
#include <iostream>
#include <iomanip> // 用于格式化输出时间
#include <sstream>

User::User(string n, string id, int maxCount, int maxDays)
{
  name = n;
  userId = id;
  maxBorrowCount = maxCount;
  maxBorrowDays = maxDays;
  currentBorrowCount = 0;
  unpaidFine = 0.0;
}

User::~User() {}

string User::getUserId() const { return userId; }
// 一下是借书要满足的5个规则
// 借书函数
bool User::borrowResource(LibraryResource *res)
{
  if (res == nullptr)
    return false;
  // 规则1：资源必须有库存
  cout << "\n[借阅尝试] 用户 " << name << " 尝试借阅《" << res->getTitle() << "》..." << endl;

  // 规则2：有巨额欠款或达到借书上限，不能借
  if (unpaidFine >= 10.0)
  {
    cout << ">>> 借阅失败：您有超过 10 元的未缴罚款，已被拉入黑名单！请先缴费。" << endl;
    return false;
  }
  // 规则3：当前借阅数量不能超过上限
  if (currentBorrowCount >= maxBorrowCount)
  {
    cout << ">>> 借阅失败：已达到最大借阅上限 (" << maxBorrowCount << "本)！" << endl;
    return false;
  }

  // 规则4：检查名下是否有逾期未还的资源
  time_t nowCheck = time(nullptr);
  for (const auto &r : borrowedHistory)
  {
    int days = difftime(nowCheck, r.borrowTime) / (60 * 60 * 24);
    if (days > maxBorrowDays)
    {
      cout << ">>> 借阅失败：您有逾期未还的资源（已借 " << days
           << " 天，超过 " << maxBorrowDays << " 天），请先归还！" << endl;
      return false;
    }
  }
  // 规则5：资源必须有库存
  if (res->isAvailable())
  {
    res->reduceStock();
    currentBorrowCount++;

    // 记录借阅时间
    BorrowRecord record;
    record.isbn = res->getIsbn();
    record.borrowTime = time(nullptr); // 获取当前系统时间
    borrowedHistory.push_back(record);

    cout << ">>> 借阅成功！该书剩余库存: " << res->getAvailableCount() << "/" << res->getTotalCount() << endl;
    return true;
  }
  else
  {
    cout << ">>> 借阅失败：该资源已全部借出！" << endl;
    return false;
  }
}
// 归还资源函数
bool User::returnResource(LibraryResource *res) // 归还资源
{
  // 先确认自己确实借过这本，防止"没借也能还"
  bool borrowed = false;
  for (const auto &r : borrowedHistory)
    if (r.isbn == res->getIsbn())
    {
      borrowed = true;
      break;
    }

  if (!borrowed)
  {
    cout << ">>> 归还失败：您没有借阅《" << res->getTitle() << "》！" << endl;
    return false;
  }

  if (res->getAvailableCount() < res->getTotalCount())
  {
    res->addStock();
    currentBorrowCount--;

    // 查找借阅记录，计算逾期
    for (auto it = borrowedHistory.begin(); it != borrowedHistory.end(); ++it)
    {
      if (it->isbn == res->getIsbn())
      {
        time_t now = time(nullptr);
        // 计算借了多少天
        int borrowDays = difftime(now, it->borrowTime) / (60 * 60 * 24);

        if (borrowDays > maxBorrowDays)
        {
          int overdueDays = borrowDays - maxBorrowDays;
          double fine = overdueDays * 0.5;
          unpaidFine += fine;
          cout << ">>> 警告：该书已借阅 " << borrowDays << " 天，逾期 " << overdueDays
               << " 天！产生罚款: " << fine << " 元。" << endl;
        }
        else
        {
          cout << ">>> 按时归还，无罚款。借阅天数: " << borrowDays << " 天。" << endl;
        }

        borrowedHistory.erase(it); // 移除记录
        break;
      }
    }

    cout << ">>> " << name << " 成功归还了《" << res->getTitle() << "》，当前库存: " << res->getAvailableCount() << "/" << res->getTotalCount() << endl;
    return true;
  }
  else
  {
    cout << ">>> 归还失败：系统显示该资源库存已满，请勿重复归还！" << endl;
    return false;
  }
}
// 显示借阅历史函数
void User::displayHistory() const
{
  cout << "\n【" << name << " 的借阅历史】 (未缴罚款: " << unpaidFine << " 元)" << endl;
  if (borrowedHistory.empty())
  {
    cout << "暂无借阅记录。" << endl;
  }
  else
  {
    for (const auto &record : borrowedHistory)
    {
      // 格式化时间输出
      char timeStr[26];
      ctime_s(timeStr, sizeof(timeStr), &record.borrowTime);
      cout << "- 图书ISBN: " << record.isbn << " | 借出时间: " << timeStr;
    }
  }
}
// 压缩和解析借阅历史字符串
string User::getHistoryString() const // 把一叠小票压缩成一行字
{
  string res = "";
  for (const auto &rec : borrowedHistory)
  {
    res += rec.isbn + "," + to_string(rec.borrowTime) + ";";
  }
  return res;
}

void User::parseHistoryString(const string &str) // 把一行字解析成一叠小票
{
  stringstream ss(str);
  string pair;
  while (getline(ss, pair, ';'))
  {
    if (pair.empty())
      continue;
    stringstream ps(pair);
    string isbn, timeStr;
    getline(ps, isbn, ',');
    getline(ps, timeStr, ',');

    BorrowRecord rec;
    rec.isbn = isbn;
    rec.borrowTime = stol(timeStr);
    borrowedHistory.push_back(rec);
    currentBorrowCount++;
  }
}