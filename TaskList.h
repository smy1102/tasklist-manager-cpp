
#ifndef TASKLIST_H
#define TASKLIST_H

#include <string>
#include <iostream>

class TaskList {
public:
    TaskList();                                 // Default constructor
    ~TaskList();                                // Destructor
    TaskList(const TaskList& other);            // Copy constructor
    TaskList& operator=(const TaskList& rhs);   // Assignment operator

    bool empty() const;
    int size() const;

    void addBack(const std::string& task);
    bool removeFront();

    bool get(int pos, std::string& task) const;
    int find(const std::string& task) const;

    void clear();
    void printAll() const;

private:
    struct Node {
        std::string data;
        Node* prev;
        Node* next;
        Node(const std::string& d, Node* p = nullptr, Node* n = nullptr)
            : data(d), prev(p), next(n) {}
    };

    Node* head;
    Node* tail;
    int   m_size;

    // helper functions
    void copyList(const TaskList& other);
    void freeList();
    Node* getNode(int pos) const;
};

#endif // TASKLIST_H
