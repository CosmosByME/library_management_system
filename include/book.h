#ifndef BOOK_H
#define BOOK_H

#include <string>

using namespace std;

class Book
{
private:
    int bookID;
    string title;

public:
    Book(int id, const string &title);
    int getBookID() const;
    const string &getTitle() const;
};

#endif
