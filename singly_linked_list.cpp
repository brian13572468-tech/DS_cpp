#include <iostream>
#include <stdexcept>

// 1. Node Class: The basic building block of a linked list
template<typename T>
class Node {
    // We make SinglyLinkedList a friend class so it can access private members of Node
    // (such as setNext, which we want to keep hidden from the public API for safety)
    template<typename U> friend class SinglyLinkedList;

public:
    Node() : data(), next(nullptr) {}
    Node(const T &value) : data(value), next(nullptr) {}

    T &get() { return data; }
    const T &get() const { return data; }
    void set(const T &value) { data = value; }

    Node *getNext() const { return next; }

private:
    void setNext(Node *nextNode) { next = nextNode; }

    T data;
    Node *next;
};

// 2. SinglyLinkedList Class
template<typename T>
class SinglyLinkedList {
public:
    // Default Constructor: Initialize an empty list with O(1) count
    SinglyLinkedList() : head(nullptr), count(0) {}

    // Destructor: Free all nodes to prevent memory leaks (O(n))
    ~SinglyLinkedList() {
        Node<T> *now = head;
        while (now) {
            Node<T> *next = now->getNext();
            delete now;
            now = next;
        }
    }

    // Explicitly delete Copy Constructor and Copy Assignment Operator 
    // to prevent accidental shallow copies of dynamically allocated nodes
    SinglyLinkedList(const SinglyLinkedList &other) = delete;
    SinglyLinkedList &operator=(const SinglyLinkedList &other) = delete;

    Node<T> *getHead() const { return head; }

    // Insertion: Insert a new node with value 'value' AFTER node 'after'
    // Time Complexity: O(1) if 'after' node is provided; O(1) if inserting at the head
    Node<T> *insert(T value, Node<T> *after = nullptr) {
        Node<T> *newNode = new Node<T>(value);
        if (after == nullptr) {
            // Insert at the head of the list
            newNode->setNext(head);
            head = newNode;
        } else {
            // Insert in the middle or at the end
            newNode->setNext(after->getNext());
            after->setNext(newNode);
        }
        ++count; // Update logical size in O(1)
        return newNode;
    }

    // Removal: Remove the specified 'node' from the list
    // Time Complexity: O(n) (requires traversing the list to find the parent node)
    void remove(Node<T> *node) {
        if (head == nullptr || node == nullptr) return;

        // Special case: removing the head node (O(1))
        if (head == node) {
            Node<T> *temp = head;
            head = head->getNext();
            delete temp;
            --count;
            return;
        }

        // General case: Traverse to find the node BEFORE the target node
        Node<T> *now = head;
        while (now->getNext() != nullptr && now->getNext() != node) {
            now = now->getNext();
        }

        // If the target node is found in the list, bypass and delete it
        if (now->getNext() == node) {
            Node<T> *temp = now->getNext();
            now->setNext(temp->getNext());
            delete temp;
            --count; // Update logical size in O(1)
        }
    }

    // Reversal: In-place singly linked list reversal (O(n) Time, O(1) Space)
    void reverse() {
        Node<T> *prev = nullptr;
        Node<T> *now = head;
        Node<T> *next = nullptr;
        while (now != nullptr) {
            next = now->getNext(); // Temporarily store next node
            now->setNext(prev);    // Reverse the current link
            prev = now;            // Move prev one step forward
            now = next;            // Move now one step forward
        }
        head = prev; // Update head pointer
    }

    // Find: Search for a node with the specified value (O(n) Linear Search)
    Node<T> *find(const T &value) const {
        Node<T> *now = head;
        while (now != nullptr) {
            if (now->get() == value)
                return now;
            now = now->getNext();
        }
        return nullptr;
    }

    // Size accessor: Highly optimized O(1) size retriever (using count variable)
    size_t size() const {
        return count;
    }

    // Helper function to print the list to the terminal
    void print() const {
        Node<T> *now = head;
        std::cout << "List contents: ";
        while (now != nullptr) {
            std::cout << now->get() << " -> ";
            now = now->getNext();
        }
        std::cout << "nullptr (size: " << size() << ")" << std::endl << std::endl;
    }

private:
    Node<T> *head; // Pointer to the first node of the list
    size_t count;  // Logical count of nodes in the list
};

int main() {
    SinglyLinkedList<int> list;
    std::cout << "--- Initial Empty List ---" << std::endl;
    list.print();

    // Test Insertion: insert at the head
    std::cout << "--- Inserting 10, 20, 30 at the head ---" << std::endl;
    Node<int> *n1 = list.insert(10); // [10]
    Node<int> *n2 = list.insert(20); // [20] -> [10]
    Node<int> *n3 = list.insert(30); // [30] -> [20] -> [10]
    list.print();

    // Test Insertion: insert after a specific node
    std::cout << "--- Inserting 99 after node 20 ---" << std::endl;
    list.insert(99, n2); // Expect: [30] -> [20] -> [99] -> [10]
    list.print();

    // Test Find
    int search_val = 99;
    std::cout << "--- Searching for value " << search_val << " ---" << std::endl;
    Node<int> *found = list.find(search_val);
    if (found != nullptr) {
        std::cout << "Found node with value: " << found->get() << std::endl << std::endl;
    } else {
        std::cout << "Value not found." << std::endl << std::endl;
    }

    // Test Reversal
    std::cout << "--- Reversing the Linked List ---" << std::endl;
    list.reverse(); // Expect: [10] -> [99] -> [20] -> [30]
    list.print();

    // Test Removal: remove head
    std::cout << "--- Removing the current head node (10) ---" << std::endl;
    list.remove(list.getHead()); // Expect: [99] -> [20] -> [30]
    list.print();

    // Test Removal: remove middle element
    std::cout << "--- Removing node 20 ---" << std::endl;
    list.remove(n2); // Expect: [99] -> [30]
    list.print();

    return 0;
}