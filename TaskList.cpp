
#include "TaskList.h"

// ------------------ Private Helper Functions ------------------

void TaskList::freeList() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
    m_size = 0;
}

void TaskList::copyList(const TaskList& other) {
    head = tail = nullptr;
    m_size = 0;
    Node* curr = other.head;
    while (curr != nullptr) {
        addBack(curr->data);
        curr = curr->next;
    }
}

TaskList::Node* TaskList::getNode(int pos) const {
    if (pos < 0 || pos >= m_size) {
        return nullptr;
    }
    Node* curr;
    // choose direction for efficiency
    if (pos < m_size / 2) {
        curr = head;
        for (int i = 0; i < pos; ++i)
            curr = curr->next;
    } else {
        curr = tail;
        for (int i = m_size - 1; i > pos; --i)
            curr = curr->prev;
    }
    return curr;
}

// ------------------ Public Member Functions ------------------

TaskList::TaskList() : head(nullptr), tail(nullptr), m_size(0) {}

TaskList::~TaskList() {
    freeList();
}

TaskList::TaskList(const TaskList& other) : head(nullptr), tail(nullptr), m_size(0) {
    copyList(other);
}

TaskList& TaskList::operator=(const TaskList& rhs) {
    if (this != &rhs) {
        freeList();
        copyList(rhs);
    }
    return *this;
}

bool TaskList::empty() const {
    return m_size == 0;
}

int TaskList::size() const {
    return m_size;
}

void TaskList::addBack(const std::string& task) {
    Node* newNode = new Node(task, tail, nullptr);
    if (tail != nullptr)
        tail->next = newNode;
    else
        head = newNode; // list was empty
    tail = newNode;
    ++m_size;
}

bool TaskList::removeFront() {
    if (head == nullptr)
        return false;
    Node* temp = head;
    head = head->next;
    if (head != nullptr)
        head->prev = nullptr;
    else
        tail = nullptr; // list became empty
    delete temp;
    --m_size;
    return true;
}

bool TaskList::get(int pos, std::string& task) const {
    Node* node = getNode(pos);
    if (node == nullptr)
        return false;
    task = node->data;
    return true;
}

int TaskList::find(const std::string& task) const {
    Node* curr = head;
    int index = 0;
    while (curr != nullptr) {
        if (curr->data == task)
            return index;
        curr = curr->next;
        ++index;
    }
    return -1;
}

void TaskList::clear() {
    freeList();
}

void TaskList::printAll() const {
    Node* curr = head;
    while (curr != nullptr) {
        std::cerr << curr->data << std::endl;
        curr = curr->next;
    }
}
