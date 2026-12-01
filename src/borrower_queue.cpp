#include "borrower_queue.h"
#include "borrower.h"
#include <iostream>

using namespace std;

class BorrowerQueueNode
{
public:
    Borrower *borrower;
    BorrowerQueueNode *next;

    explicit BorrowerQueueNode(Borrower *borrower) : borrower(borrower), next(nullptr) {}
};

BorrowerQueue::BorrowerQueue() : front(nullptr), rear(nullptr) {}

void BorrowerQueue::enqueue(Borrower *borrower)
{
    BorrowerQueueNode *newNode = new BorrowerQueueNode(borrower);
    if (rear == nullptr)
    {
        front = rear = newNode;
        return;
    }
    rear->next = newNode;
    rear = newNode;
}

Borrower *BorrowerQueue::dequeue()
{
    if (front == nullptr)
    {
        return nullptr;
    }
    BorrowerQueueNode *temp = front;
    front = front->next;
    if (front == nullptr)
    {
        rear = nullptr;
    }
    Borrower *borrower = temp->borrower;
    delete temp;
    return borrower;
}

bool BorrowerQueue::isEmpty() const
{
    return front == nullptr;
}

void BorrowerQueue::printQueue() const
{
    BorrowerQueueNode *current = front;
    while (current != nullptr)
    {
        cout << "Borrower ID: " << current->borrower->getBorrowerID() << ", Name: " << current->borrower->getName() << endl;
        current = current->next;
    }
}


BorrowerQueue::~BorrowerQueue()
{
    while (!isEmpty())
    {
        dequeue();
    }
}
