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
    Book(int id, string title);
    int getBookID() const;
    string getTitle() const;
    void setBookID(int id);
    void setTitle(string title);
    ~Book();
};

#endif
