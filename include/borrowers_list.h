#ifndef BORROWERS_LIST_H
#define BORROWERS_LIST_H

class Borrower;
class BorrowerListNode;

class BorrowerList
{
public:
    BorrowerList();
    void addBorrower(Borrower *borrower);
    Borrower *findBorrower(int borrowerID);
    void removeBorrower(int borrowerID);
    void sortBorrowersByID();
    bool isEmpty() const;
    void printBorrowers() const;
    ~BorrowerList();

private:
    BorrowerListNode *head;
};

#endif
