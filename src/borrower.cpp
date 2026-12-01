#include "borrower.h"

using namespace std;

Borrower::Borrower(int id, const string &name) : borrowerID(id), name(name) {}

int Borrower::getBorrowerID() const
{
    return borrowerID;
}

const string &Borrower::getName() const
{
    return name;
}
