#ifndef EVENTS_STACK_H
#define EVENTS_STACK_H

#include <string>

using namespace std;

class EventStackNode;

class EventStack
{
public:
    EventStack();
    void push(const string &description);
    void pop();
    bool isEmpty() const;
    void printEvents() const;
    ~EventStack();

private:
    EventStackNode *top;
};

#endif
