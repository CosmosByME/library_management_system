#ifndef BOOK_LIST_H
#define BOOK_LIST_H

class Book;
class Borrower;
class BookListNode;

class BookList
{
public:
    BookList();
    void addBook(Book *book);
    void rentBook(int bookID, Borrower *borrower);
    void returnBook(int bookID);
    Book *findBook(int bookID);
    bool removeBook(int bookID);
    void sortBooksByID();
    bool isEmpty() const;
    bool isBookAvailable(int bookID) const;
    void printBooks() const;
    void printWaitingList(int bookID) const;
    int getCurrentBorrowerID(int bookID) const;
    ~BookList();

private:
    BookListNode *head;
};

#endif
