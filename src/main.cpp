#include <iostream>
#include <string>
#include "book.h"
#include "book_list.h"
#include "borrower.h"
#include "borrower_queue.h"
#include "borrowers_list.h"
#include "events_stack.h"

using namespace std;

int main()
{
    EventStack eventStack;
    BorrowerQueue borrowerQueue;
    BorrowerList borrowerList;
    BookList bookList;

    int choice;

    do
    {
        cout << endl
             << "==============================" << endl;
        cout << "Library Management System" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Delete Book" << endl;
        cout << "3. Rent Book" << endl;
        cout << "4. Return Book" << endl;
        cout << "5. Add Borrower" << endl;
        cout << "6. Delete Borrower" << endl;
        cout << "7. Sort Books by ID" << endl;
        cout << "8. Sort Borrowers by ID" << endl;
        cout << "9. Print Books" << endl;
        cout << "10. Print Borrowers" << endl;
        cout << "11. Print Waiting List for a Book" << endl;
        cout << "12. Print Events" << endl;
        cout << "13. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            cout << "Enter Book ID: ";
            int bookID;
            bool bookExists;
            do
            {
                cin >> bookID;
                bookExists = bookList.findBook(bookID) != nullptr;
                if (bookID <= 0)
                {
                    cout << "Book ID must be a positive integer. Please try again: ";
                }
                else if (bookExists)
                {
                    cout << "Book ID already exists. Please enter a different Book ID: ";
                }
            } while (bookID <= 0 || bookExists);
            cout << "Enter Book Title: ";
            string title;
            cin.ignore();
            getline(cin, title);
            Book *newBook = new Book(bookID, title);
            bookList.addBook(newBook);
            cout << "Book added successfully." << endl;
            break;
        }
        case 2:
        {
            cout << "Enter Book ID to delete: ";
            int deleteBookID;
            do
            {
                cin >> deleteBookID;
                if (deleteBookID <= 0)
                {
                    cout << "Book ID must be a positive integer. Please try again: ";
                }
            } while (deleteBookID <= 0);
            bool isRemoved = bookList.removeBook(deleteBookID);
            if (isRemoved)
            {
                cout << "Book deleted successfully." << endl;
            }
            else
            {
                cout << "Book not found." << endl;
            }
            break;
        }
        case 3:
        {
            cout << "Enter Book ID to rent: ";
            int rentBookID;
            bool bookExists;
            do
            {
                cin >> rentBookID;
                bookExists = bookList.findBook(rentBookID) != nullptr;
                if (rentBookID <= 0 || !bookExists)
                {
                    cout << "Invalid Book ID. Please enter a valid Book ID: ";
                }
            } while (rentBookID <= 0 || !bookExists);

            if (bookList.isBookAvailable(rentBookID))
            {
                cout << "Enter Borrower ID: ";
                int borrowerID;
                Borrower *borrower;
                do
                {
                    cin >> borrowerID;
                    borrower = borrowerList.findBorrower(borrowerID);
                    if (borrowerID <= 0 || borrower == nullptr)
                    {
                        cout << "Invalid Borrower ID. Please enter a valid Borrower ID: ";
                    }
                } while (borrowerID <= 0 || borrower == nullptr);
                bookList.rentBook(rentBookID, borrower);
                eventStack.push("Book " + bookList.findBook(rentBookID)->getTitle() + "(" + to_string(rentBookID) + ")" + " rented by " + borrower->getName() + "(" + to_string(borrowerID) + ")");
                cout << "Book rented successfully." << endl;
            }
            else
            {
                cout << "Book is not available for rent, but you can join the waiting list." << endl;
                cout << "Enter Borrower ID: ";
                int borrowerID;
                Borrower *borrower;
                do
                {
                    cin >> borrowerID;
                    borrower = borrowerList.findBorrower(borrowerID);
                    if (borrowerID <= 0 && borrower == nullptr)
                    {
                        cout << "Invalid Borrower ID. Please enter a valid Borrower ID: ";
                    }
                } while (borrowerID <= 0 || borrower == nullptr);
                bookList.rentBook(rentBookID, borrower);
                eventStack.push("Borrower " + borrower->getName() + "(" + to_string(borrowerID) + ")" + " added to waiting list for Book " + bookList.findBook(rentBookID)->getTitle() + "(" + to_string(rentBookID) + ")");
                cout << "Borrower added to waiting list successfully." << endl;
            }
            break;
        }
        case 4:
        {
            cout << "Enter Book ID to return: ";
            int returnBookID;
            Book *bookForReturn;
            do
            {
                cin >> returnBookID;
                bookForReturn = bookList.findBook(returnBookID);
                if (returnBookID <= 0 || bookForReturn == nullptr)
                {
                    cout << "Invalid Book ID. Please enter a valid Book ID: ";
                }
            } while (returnBookID <= 0 || bookForReturn == nullptr);
            if (bookList.isBookAvailable(returnBookID))
            {
                cout << "This book is not currently rented out." << endl;
            }
            else
            {
                bookList.returnBook(returnBookID);
                eventStack.push("Book " + bookForReturn->getTitle() + "(" + to_string(returnBookID) + ")" + " returned");
                cout << "Book returned successfully." << endl;
                int newBorrowerID = bookList.getCurrentBorrowerID(returnBookID);
                if (newBorrowerID != -1)
                {
                    eventStack.push("Book " + bookForReturn->getTitle() + "(" + to_string(returnBookID) + ")" + " rented by Borrower " + borrowerList.findBorrower(newBorrowerID)->getName() + "(" + to_string(newBorrowerID) + ")");
                    cout << "Book rented to next borrower in waiting list: Borrower ID " << newBorrowerID << endl;
                }
            }
            break;
        }
        case 5:
        {
            cout << "Enter Borrower ID: ";
            int newBorrowerID;
            bool borrowerExists;
            do
            {
                cin >> newBorrowerID;
                borrowerExists = borrowerList.findBorrower(newBorrowerID) != nullptr;
                if (newBorrowerID <= 0 || borrowerExists)
                {
                    cout << "Invalid Borrower ID. Please enter a valid Borrower ID: ";
                }
            } while (newBorrowerID <= 0 || borrowerExists);
            cout << "Enter Borrower Name: ";
            string borrowerName;
            cin.ignore();
            getline(cin, borrowerName);
            Borrower *newBorrower = new Borrower(newBorrowerID, borrowerName);
            borrowerList.addBorrower(newBorrower);
            cout << "Borrower added successfully." << endl;
            break;
        }
        case 6:
        {
            cout << "Enter Borrower ID to delete: ";
            int deleteBorrowerID;
            bool borrowerExists;
            do
            {
                cin >> deleteBorrowerID;
                borrowerExists = borrowerList.findBorrower(deleteBorrowerID) != nullptr;
                if (deleteBorrowerID <= 0 || !borrowerExists)
                {
                    cout << "Borrower ID not found. Please try again: ";
                }
            } while (deleteBorrowerID <= 0 || !borrowerExists);
            borrowerList.removeBorrower(deleteBorrowerID);
            cout << "Borrower deleted successfully." << endl;
            break;
        }
        case 7:
        {
            bookList.sortBooksByID();
            cout << "Books sorted by ID successfully." << endl;
            break;
        }
        case 8:
        {
            borrowerList.sortBorrowersByID();
            cout << "Borrowers sorted by ID successfully." << endl;
            break;
        }
        case 9:
        {
            bookList.printBooks();
            break;
        }
        case 10:
        {
            borrowerList.printBorrowers();
            break;
        }
        case 11:
        {
            cout << "Enter Book ID: ";
            int bookID;
            cin >> bookID;
            bookList.printWaitingList(bookID);
            break;
        }
        case 12:
        {
            eventStack.printEvents();
            break;
        }
        case 13:
        {
            cout << "Exiting..." << endl;
            break;
        }
        default:
        {
            cout << "Invalid choice. Please try again." << endl;
        }
        }
    } while (choice != 13);

    return 0;
}