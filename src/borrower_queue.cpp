#include "borrower_queue.h"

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

BorrowerQueue::~BorrowerQueue()
{
    while (!isEmpty())
    {
        dequeue();
    }
}
