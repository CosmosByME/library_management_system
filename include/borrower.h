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
    Borrower(int id, string name);
    int getBorrowerID() const;
    string getName() const;
    void setBorrowerID(int id);
    void setName(string name);
    ~Borrower();
};

#endif
