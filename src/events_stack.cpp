#include "events_stack.h"

#include <iostream>

using namespace std;

class EventStackNode
{
public:
    time_t eventTime;
    string eventDescription;
    EventStackNode *next;

    EventStackNode(time_t time, const string &description)
        : eventTime(time), eventDescription(description), next(nullptr) {}
};

EventStack::EventStack() : top(nullptr) {}

EventStack::~EventStack()
{
    while (!isEmpty())
    {
        pop();
    }
}

void EventStack::push(time_t time, const string &description)
{
    EventStackNode *newNode = new EventStackNode(time, description);
    newNode->next = top;
    top = newNode;
}

void EventStack::pop()
{
    if (top == nullptr)
    {
        return;
    }
    EventStackNode *temp = top;
    top = top->next;
    delete temp;
}

bool EventStack::isEmpty() const
{
    return top == nullptr;
}

void EventStack::printEvents() const
{
    EventStackNode *current = top;
    while (current != nullptr)
    {
        cout << "Event Time: " << ctime(&current->eventTime)
             << "Description: " << current->eventDescription << endl;
        current = current->next;
    }
}
