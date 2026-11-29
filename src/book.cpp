#include "book.h"

using namespace std;

Book::Book(int id, string title)
{
    setBookID(id);
    setTitle(title);
}

int Book::getBookID() const
{
    return bookID;
}

string Book::getTitle() const
{
    return title;
}

void Book::setBookID(int id)
{
    bookID = id;
}

void Book::setTitle(string title)
{
    this->title = title;
}

Book::~Book() {}
