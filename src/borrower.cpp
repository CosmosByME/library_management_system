#include "borrower.h"

using namespace std;

Borrower::Borrower(int id, string name)
{
    setBorrowerID(id);
    setName(name);
}

int Borrower::getBorrowerID() const
{
    return borrowerID;
}

string Borrower::getName() const
{
    return name;
}

void Borrower::setBorrowerID(int id)
{
    borrowerID = id;
}

void Borrower::setName(string name)
{
    this->name = name;
}

Borrower::~Borrower() {}
