#include "book_list.h"

#include "book.h"
#include "borrower.h"
#include "borrower_queue.h"
#include <iostream>
using namespace std;

class BookListNode
{
  public:
    Book* book;
    BookListNode* next;
    Borrower* borrower;
    BorrowerQueue borrowerQueue;

    explicit BookListNode(Book* book) : book(book), next(nullptr), borrower(nullptr), borrowerQueue() {}
};

BookList::BookList() : head(nullptr) {}

void BookList::addBook(Book* book)
{
    BookListNode* newNode = new BookListNode(book);
    if (head == nullptr)
    {
        head = newNode;
        return;
    }
    BookListNode* temp = head;
    while (temp->next != nullptr)
    {
        temp = temp->next;
    }
    temp->next = newNode;
}

Book* BookList::findBook(int bookID)
{
    BookListNode* temp = head;
    while (temp != nullptr)
    {
        if (temp->book->getBookID() == bookID)
        {
            return temp->book;
        }
        temp = temp->next;
    }
    return nullptr;
}

bool BookList::removeBook(int bookID)
{
    if (head == nullptr)
    {
        return false;
    }
    if (head->book->getBookID() == bookID)
    {
        BookListNode* temp = head;
        head = head->next;
        delete temp;
        return true;
    }
    BookListNode* current = head;
    while (current->next != nullptr)
    {
        if (current->next->book->getBookID() == bookID)
        {
            BookListNode* temp = current->next;
            current->next = current->next->next;
            delete temp;
            return true;
        }
        current = current->next;
    }
    return false;
}

void BookList::rentBook(int bookID, Borrower* borrower)
{
    BookListNode* temp = head;
    while (temp != nullptr)
    {
        if (temp->book->getBookID() == bookID)
        {
            if (temp->borrower == nullptr)
            {
                temp->borrower = borrower;
            }
            else
            {
                temp->borrowerQueue.enqueue(borrower);
            }
            return;
        }
        temp = temp->next;
    }
}

void BookList::returnBook(int bookID)
{
    BookListNode* temp = head;
    while (temp != nullptr)
    {
        if (temp->book->getBookID() == bookID)
        {
            if (temp->borrowerQueue.isEmpty())
            {
                temp->borrower = nullptr;
            }
            else
            {
                temp->borrower = temp->borrowerQueue.dequeue();
            }
            return;
        }
        temp = temp->next;
    }
}

bool BookList::isBookAvailable(int bookID) const
{
    BookListNode* temp = head;
    while (temp != nullptr)
    {
        if (temp->book->getBookID() == bookID)
        {
            return temp->borrower == nullptr;
        }
        temp = temp->next;
    }
    return false;
}

int BookList::getCurrentBorrowerID(int bookID) const
{
    BookListNode* temp = head;
    while (temp != nullptr)
    {
        if (temp->book->getBookID() == bookID)
        {
            if (temp->borrower != nullptr)
            {
                return temp->borrower->getBorrowerID();
            }
            return -1;
        }
        temp = temp->next;
    }
    return -2;
}

void BookList::sortBooksByID()
{
    if (head == nullptr || head->next == nullptr)
    {
        return;
    }

    bool swapped;
    do
    {
        swapped = false;
        BookListNode* previous = nullptr;
        BookListNode* current = head;

        while (current->next != nullptr)
        {
            BookListNode* next = current->next;
            if (current->book->getBookID() > next->book->getBookID())
            {
                current->next = next->next;
                next->next = current;
                if (previous == nullptr)
                {
                    head = next;
                }
                else
                {
                    previous->next = next;
                }
                previous = next;
                swapped = true;
            }
            else
            {
                previous = current;
                current = next;
            }
        }
    } while (swapped);
}

bool BookList::isEmpty() const { return head == nullptr; }

void BookList::printBooks() const
{
    BookListNode* temp = head;
    while (temp != nullptr)
    {
        cout << "Book ID: " << temp->book->getBookID() << ", Title: " << temp->book->getTitle();
        if (temp->borrower != nullptr)
        {
            cout << ", Borrowed by: " << temp->borrower->getName();
        }
        else
        {
            cout << ", Available";
        }
        cout << endl;
        temp = temp->next;
    }
}

void BookList::printWaitingList(int bookID) const
{
    BookListNode* temp = head;
    while (temp != nullptr)
    {
        if (temp->book->getBookID() == bookID)
        {
            if (temp->borrowerQueue.isEmpty())
            {
                cout << "No borrowers in the waiting list for Book ID: " << bookID << endl;
            }
            else
            {
                cout << "Waiting list for Book ID: " << bookID << endl;
                temp->borrowerQueue.printQueue();
            }
            return;
        }
        temp = temp->next;
    }
    cout << "Book ID: " << bookID << " not found." << endl;
}

BookList::~BookList()
{
    while (!isEmpty())
    {
        BookListNode* next = head->next;
        delete head;
        head = next;
    }
}
