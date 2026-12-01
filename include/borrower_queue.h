#ifndef BORROWER_QUEUE_H
#define BORROWER_QUEUE_H

class Borrower;
class BorrowerQueueNode;

class BorrowerQueue
{
public:
    BorrowerQueue();
    void enqueue(Borrower *borrower);
    Borrower *dequeue();
    bool isEmpty() const;
    void printQueue() const;
    ~BorrowerQueue();

private:
    BorrowerQueueNode *front;
    BorrowerQueueNode *rear;
};

#endif
