#include "book.h"

using namespace std;

Book::Book(int id, const string &title) : bookID(id), title(title) {}

int Book::getBookID() const
{
    return bookID;
}

const string &Book::getTitle() const
{
    return title;
}
