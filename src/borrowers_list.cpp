#include "borrowers_list.h"

#include "borrower.h"
#include <iostream>

using namespace std;

class BorrowerListNode
{
public:
    Borrower *borrower;
    BorrowerListNode *next;

    explicit BorrowerListNode(Borrower *borrower) : borrower(borrower), next(nullptr) {}
};

BorrowerList::BorrowerList() : head(nullptr) {}

void BorrowerList::addBorrower(Borrower *borrower)
{
    BorrowerListNode *newNode = new BorrowerListNode(borrower);
    if (head == nullptr)
    {
        head = newNode;
        return;
    }
    BorrowerListNode *temp = head;
    while (temp->next != nullptr)
    {
        temp = temp->next;
    }
    temp->next = newNode;
}

Borrower *BorrowerList::findBorrower(int borrowerID)
{
    BorrowerListNode *temp = head;
    while (temp != nullptr)
    {
        if (temp->borrower->getBorrowerID() == borrowerID)
        {
            return temp->borrower;
        }
        temp = temp->next;
    }
    return nullptr;
}

void BorrowerList::removeBorrower(int borrowerID)
{
    if (head == nullptr)
    {
        return;
    }
    if (head->borrower->getBorrowerID() == borrowerID)
    {
        BorrowerListNode *temp = head;
        head = head->next;
        delete temp;
        return;
    }
    BorrowerListNode *current = head;
    while (current->next != nullptr)
    {
        if (current->next->borrower->getBorrowerID() == borrowerID)
        {
            BorrowerListNode *temp = current->next;
            current->next = current->next->next;
            delete temp;
            return;
        }
        current = current->next;
    }
}

void BorrowerList::sortBorrowersByID()
{
    if (head == nullptr || head->next == nullptr)
    {
        return;
    }

    bool swapped;
    do
    {
        swapped = false;
        BorrowerListNode *current = head;
        while (current->next != nullptr)
        {
            if (current->borrower->getBorrowerID() > current->next->borrower->getBorrowerID())
            {
                Borrower *tempBorrower = current->borrower;
                current->borrower = current->next->borrower;
                current->next->borrower = tempBorrower;
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
}

bool BorrowerList::isEmpty() const
{
    return head == nullptr;
}

void BorrowerList::printBorrowers() const
{
    BorrowerListNode *temp = head;
    while (temp != nullptr)
    {
        cout << "Borrower ID: " << temp->borrower->getBorrowerID()
             << ", Name: " << temp->borrower->getName() << endl;
        temp = temp->next;
    }
}

BorrowerList::~BorrowerList()
{
    while (!isEmpty())
    {
        BorrowerListNode *next = head->next;
        delete head;
        head = next;
    }
}
