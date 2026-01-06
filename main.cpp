
#include "TaskList.h"
#include <iostream>
#include <cassert>
using namespace std;

int main() {
    TaskList list;

    // Test empty list
    assert(list.empty());
    assert(list.size() == 0);
    string task;

    // Test addBack
    list.addBack("Task A");
    list.addBack("Task B");
    list.addBack("Task C");
    assert(!list.empty());
    assert(list.size() == 3);

    // Test get
    assert(list.get(0, task) && task == "Task A");
    assert(list.get(1, task) && task == "Task B");
    assert(!list.get(3, task)); // out of bounds

    // Test find
    assert(list.find("Task B") == 1);
    assert(list.find("Nonexistent") == -1);

    // Test removeFront
    assert(list.removeFront()); // removes Task A
    assert(list.size() == 2);
    assert(list.get(0, task) && task == "Task B");

    // Test copy constructor
    TaskList copy(list);
    assert(copy.size() == 2);
    assert(copy.find("Task B") == 0);

    // Test assignment operator
    TaskList assign;
    assign = list;
    assert(assign.size() == 2);
    assert(assign.find("Task C") == 1);

    // Test clear
    list.clear();
    assert(list.empty());

    cerr << "All tests passed!" << endl;
    return 0;
}
