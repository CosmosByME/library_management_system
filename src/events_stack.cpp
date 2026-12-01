#include "events_stack.h"

#include <iostream>

using namespace std;

class EventStackNode
{
public:
    string eventDescription;
    EventStackNode *next;

    EventStackNode(const string &description)
        : eventDescription(description), next(nullptr) {}
};

EventStack::EventStack() : top(nullptr) {}

EventStack::~EventStack()
{
    while (!isEmpty())
    {
        pop();
    }
}

void EventStack::push(const string &description)
{
    EventStackNode *newNode = new EventStackNode(description);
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
        cout << "Description: " << current->eventDescription << endl;
        current = current->next;
    }
}
