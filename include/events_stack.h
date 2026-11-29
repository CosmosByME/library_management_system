#ifndef EVENTS_STACK_H
#define EVENTS_STACK_H

#include <ctime>
#include <string>

using namespace std;

class EventStackNode;

class EventStack
{
public:
    EventStack();
    ~EventStack();
    void push(time_t time, const string &description);
    void pop();
    bool isEmpty() const;
    void printEvents() const;

private:
    EventStackNode *top;
};

#endif
