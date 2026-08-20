#include <iostream>
#include <cstring>   // For std::memcpy
#include <stdexcept> // For std::out_of_range

template<typename T>
class vector {
public:
    // 1. Default Constructor: initialize to empty
    vector() : _data(nullptr), _size(0), _capacity(0) {}

    // 2. Size Constructor: allocate initial fixed capacity
    vector(size_t size) : _size(size), _capacity(size) { 
        _data = new T[_capacity]; 
    }

    // 3. Destructor: free allocated memory
    ~vector() { 
        delete[] _data; 
    }

    // 4. Copy Constructor: Deep copy for safety
    vector(const vector<T> &rhs) : _size(rhs._size), _capacity(rhs._capacity) {
        if (_capacity) {
            _data = new T[_capacity];
            std::memcpy(_data, rhs._data, _size * sizeof(T)); //
        } else {
            _data = nullptr;
        }
    }

    // 5. Copy Assignment Operator: Deep copy and prevent leaks
    vector<T> &operator=(const vector<T> &rhs) {
        if (this != &rhs) {
            delete[] _data; 
            _size = rhs._size; 
            _capacity = rhs._capacity;
            if (_capacity) {
                _data = new T[_capacity];
                std::memcpy(_data, rhs._data, _size * sizeof(T));
            } else {
                _data = nullptr;
            }
        }
        return *this;
    }

    // 6. Move Constructor: Directly steal the pointer (O(1) Optimization)
    vector(vector<T> &&rhs) noexcept : _data(rhs._data), _size(rhs._size), _capacity(rhs._capacity) {
        rhs._data = nullptr;
        rhs._size = 0;
        rhs._capacity = 0;
    }

    // 7. Move Assignment Operator: Directly steal the pointer
    vector<T> &operator=(vector<T> &&rhs) noexcept {
        if (this != &rhs) {
            delete[] _data;
            _data = rhs._data;
            _size = rhs._size;
            _capacity = rhs._capacity;
            rhs._data = nullptr;
            rhs._size = 0;
            rhs._capacity = 0;
        }
        return *this;
    }

    // 8. Subscript Operators: Access element with bounds checking
    T &operator[](size_t index) { 
        if (index >= _size) throw std::out_of_range("Index out of range");
        return _data[index];
    }
    const T &operator[](size_t index) const {
        if (index >= _size) throw std::out_of_range("Index out of range");
        return _data[index];
    }

    // 9. Basic Accessors
    size_t size() const { return _size; } 
    size_t capacity() const { return _capacity; } 
    bool empty() const { return _size == 0; } 

    // 10. Core Operation: push_back (Amortized O(1))
    void push_back(const T &value) {
        if (_size >= _capacity) {
            _capacity = _capacity ? _capacity * 2 : 1; // Double the capacity
            T *new_data = new T[_capacity];
            if (_data) {
                std::memcpy(new_data, _data, _size * sizeof(T));
                delete[] _data;
            }
            _data = new_data;
        }
        _data[_size++] = value;
    }

    // 11. Core Operation: pop_back (O(1))
    void pop_back() {
        if (_size == 0) throw std::out_of_range("No elements to pop");
        _data[--_size].~T(); // Explicitly call destructor for the removed element
    }

    // 12. Core Operation: clear (O(n))
    void clear() {
        for (size_t i = 0; i < _size; ++i) {
            _data[i].~T(); // Call destructor for each element
        }
        _size = 0;
    }

    // 13. Core Operation: reserve (O(n))
    void reserve(size_t new_capacity) {
        if (new_capacity > _capacity) {
            T *new_data = new T[new_capacity];
            if (_data) {
                std::memcpy(new_data, _data, _size * sizeof(T));
                delete[] _data; 
            }
            _data = new_data; 
            _capacity = new_capacity;
        }
    }

    // 14. Iterators: Enable range-based for loops
    T *begin() { return _data; }
    T *end() { return _data + _size; }
    const T *begin() const { return _data; }
    const T *end() const { return _data + _size; }
private:
    T *_data;        // Pointer to the dynamically allocated array
    size_t _size;    // Current number of elements
    size_t _capacity; // Current allocated capacity
};

int main() {
    // Test basic operations and dynamic resizing
    vector<int> vec;
    std::cout << "--- Initial State ---" << std::endl;
    std::cout << "Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl << std::endl;

    std::cout << "--- Pushing Elements (Dynamic Resizing Triggered) ---" << std::endl;
    vec.push_back(8);
    std::cout << "Pushed 8 -> Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl;
    vec.push_back(-3);
    std::cout << "Pushed -3 -> Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl;
    vec.push_back(6); // Capacity doubles from 2 to 4 here
    std::cout << "Pushed 6 -> Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl;
    vec.push_back(0);
    std::cout << "Pushed 0 -> Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl;
    vec.push_back(-1); // Capacity doubles from 4 to 8 here
    std::cout << "Pushed -1 -> Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl << std::endl;

    // Test Iterators and Range-based for loop
    std::cout << "--- Elements in Vector (Range-based for loop) ---" << std::endl;
    std::cout << "Contents: [ ";
    for (auto x : vec) {
        std::cout << x << " ";
    }
    std::cout << "]" << std::endl << std::endl;

    // Test pop_back
    std::cout << "--- Popping Last Element ---" << std::endl;
    vec.pop_back();
    std::cout << "After pop_back -> Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl;
    std::cout << "Current Last Element: " << vec[vec.size() - 1] << std::endl << std::endl;

    // Test reserve
    std::cout << "--- Reserving Capacity to 20 ---" << std::endl;
    vec.reserve(20);
    std::cout << "After reserve(20) -> Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl << std::endl;

    // Test clear
    std::cout << "--- Clearing Vector ---" << std::endl;
    vec.clear();
    std::cout << "After clear() -> Size: " << vec.size() << ", Capacity: " << vec.capacity() << std::endl;
    std::cout << "Is empty: " << (vec.empty() ? "True" : "False") << std::endl;

    return 0;
}