// Magazine.h
#ifndef MAGAZINE_H
#define MAGAZINE_H
#include "LibraryResource.h"
class Magazine : public LibraryResource
{
private:
  int issueNo;

public:
  Magazine(string t, string i, string p, double pr, int total, int issue);
  void showInfo() const override;

  string getType() const override { return "Magazine"; }
  int getIssueNo() const { return issueNo; }
  void setIssueNo(int i) { issueNo = i; }
};
#endif