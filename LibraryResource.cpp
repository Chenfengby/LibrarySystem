#include "LibraryResource.h"

LibraryResource::LibraryResource(string t, string i, string p, double pr, int total)
{
  title = t;
  isbn = i;
  publisher = p;
  price = pr;
  totalCount = total;
  availableCount = total;
}

LibraryResource::~LibraryResource() {}

string LibraryResource::getIsbn() const { return isbn; }
string LibraryResource::getTitle() const { return title; }
double LibraryResource::getPrice() const { return price; }