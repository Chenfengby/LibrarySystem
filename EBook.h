// EBook.h
#ifndef EBOOK_H
#define EBOOK_H
#include "LibraryResource.h"
class EBook : public LibraryResource
{
private:
  string fileFormat;

public:
  EBook(string t, string i, string p, double pr, int total, string format);
  void showInfo() const override;

  string getType() const override { return "EBook"; }
  string getFileFormat() const { return fileFormat; }
  void setFileFormat(const string &f) { fileFormat = f; }
};
#endif