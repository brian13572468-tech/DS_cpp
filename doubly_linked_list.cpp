#include <iostream>
#include <stdexcept>

// 1. Node Class for Doubly Linked List
template<typename T>
class Node {
    // Grant DoublyLinkedList friend status to access private setNext and setPrev
    template<typename U> friend class DoublyLinkedList;

public:
    Node() : data(), next(nullptr), prev(nullptr) {}
    Node(const T &value) : data(value), next(nullptr), prev(nullptr) {}

    T &get() { return data; }
    const T &get() const { return data; }
    void set(const T &value) { data = value; }

    Node *getNext() const { return next; }
    Node *getPrev() const { return prev; }

private:
    void setNext(Node *nextNode) { next = nextNode; }
    void setPrev(Node *prevNode) { prev = prevNode; }

    T data;
    Node *next;
    Node *prev;
};

// 2. DoublyLinkedList Class
template<typename T>
class DoublyLinkedList {
public:
    DoublyLinkedList() : head(nullptr), count(0) {}

    // Destructor: Safely free all nodes (O(n))
    ~DoublyLinkedList() {
        Node<T> *now = head;
        while (now) {
            Node<T> *next = now->getNext();
            delete now;
            now = next;
        }
    }

    // Disable copy constructor and assignment operator to prevent shallow copy bugs
    DoublyLinkedList(const DoublyLinkedList &other) = delete;
    DoublyLinkedList &operator=(const DoublyLinkedList &other) = delete;

    Node<T> *getHead() const { return head; }
    size_t size() const { return count; }

    // 3. Insertion: Insert 'value' AFTER node 'after' (O(1))
    Node<T> *insert(T value, Node<T> *after = nullptr) {
        Node<T> *newNode = new Node<T>(value);
        if (after == nullptr) {
            // Insert at the head of the list
            newNode->setNext(head);
            if (head) head->setPrev(newNode);
            head = newNode;
        } else {
            // Insert in the middle or at the end
            newNode->setNext(after->getNext());
            after->setNext(newNode);
            if (newNode->getNext()) newNode->getNext()->setPrev(newNode);
            newNode->setPrev(after);
        }
        ++count; // O(1) size optimization
        return newNode;
    }

    // 4. Removal: Remove the specified 'node' (O(1) - Huge advantage over Singly Linked List!)
    void remove(Node<T> *node) {
        if (node == nullptr) return;

        // Bypass the node from previous node's perspective
        if (node->getPrev()) node->getPrev()->setNext(node->getNext());
        
        // Bypass the node from next node's perspective
        if (node->getNext()) node->getNext()->setPrev(node->getPrev());
        
        // If the node to be removed is the head, update the head pointer
        if (node == head) head = node->getNext();
        
        delete node;
        --count; // O(1) size optimization
    }

    // 5. Reversal: In-place doubly linked list reversal (O(n))
    void reverse() {
        Node<T> *prevNode = nullptr;
        Node<T> *now = head;
        Node<T> *nextNode = nullptr;
        while (now != nullptr) {
            nextNode = now->getNext();
            
            // Swap next and prev pointers for the current node
            now->setNext(prevNode);
            now->setPrev(nextNode);
            
            prevNode = now;
            now = nextNode;
        }
        head = prevNode;
    }

    // Print helper: Print forward from head to tail
    void printForward() const {
        Node<T> *now = head;
        std::cout << "Forward list:  nullptr <- ";
        while (now != nullptr) {
            std::cout << "[" << now->get() << "]";
            if (now->getNext()) std::cout << " <=> ";
            now = now->getNext();
        }
        std::cout << " -> nullptr (size: " << size() << ")" << std::endl;
    }

    // Print helper: Traverse to tail, then print backward to demonstrate bidirectional capability
    void printBackward() const {
        if (!head) {
            std::cout << "Backward list: nullptr" << std::endl;
            return;
        }
        Node<T> *now = head;
        while (now->getNext() != nullptr) {
            now = now->getNext(); // Move to tail
        }
        std::cout << "Backward list: nullptr <- ";
        while (now != nullptr) {
            std::cout << "[" << now->get() << "]";
            if (now->getPrev()) std::cout << " <=> ";
            now = now->getPrev(); // Walk backward using prev pointer
        }
        std::cout << " -> nullptr" << std::endl << std::endl;
    }

private:
    Node<T> *head;
    size_t count;
};

int main() {
    DoublyLinkedList<int> list;
    std::cout << "--- Initial Empty List ---" << std::endl;
    list.printForward();

    // Test Insertion at head
    std::cout << "--- Inserting 10, 20 at the head ---" << std::endl;
    Node<int> *n1 = list.insert(10); // [10]
    Node<int> *n2 = list.insert(20); // [20] <=> [10]
    list.printForward();
    list.printBackward();

    // Test Insertion in the middle
    std::cout << "--- Inserting 99 after node 20 ---" << std::endl;
    Node<int> *n3 = list.insert(99, n2); // Expect: [20] <=> [99] <=> [10]
    list.printForward();
    list.printBackward();

    // Test Reversal
    std::cout << "--- Reversing the Doubly Linked List ---" << std::endl;
    list.reverse(); // Expect: [10] <=> [99] <=> [20]
    list.printForward();
    list.printBackward();

    // Test Removal (Notice how we can remove 'n3' (99) instantly without traversing!)
    std::cout << "--- Instantly removing node 99 (O(1) efficiency) ---" << std::endl;
    list.remove(n3); // Expect: [10] <=> [20]
    list.printForward();
    list.printBackward();

    return 0;
}