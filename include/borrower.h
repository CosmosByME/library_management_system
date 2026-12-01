#ifndef BORROWER_H
#define BORROWER_H

#include <string>

using namespace std;

class Borrower
{
private:
    int borrowerID;
    string name;

public:
    Borrower(int id, const string &name);
    int getBorrowerID() const;
    const string &getName() const;
};

#endif
