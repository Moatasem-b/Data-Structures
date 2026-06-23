#ifndef STACK_H
#define STACK_H

#include <stdexcept>

template<class T>
class Stack {
private:
    T* data;
    size_t _capacity, _size;

    T* copy(const Stack<T>& other, size_t new_capacity);
    void expand(size_t new_capacity);
    
public:
    Stack(size_t capacity = 10);
    Stack(const Stack<T>& other);
    Stack<T>& operator=(const Stack<T>& other);
    ~Stack();

    void push(const T& new_element);
    T pop();
    T& top();
    const T& top() const;
    size_t size() const;
    bool is_empty() const;
};

template<class T>
Stack<T>::Stack(size_t capacity)
:_capacity(capacity), _size(0) {
    data = new T[_capacity];
}

template<class T>
Stack<T>::Stack(const Stack<T>& other)
:_capacity(other._capacity), _size(other._size) {
    data = copy(other, other._capacity);
}

template<class T>
Stack<T>& Stack<T>::operator=(const Stack<T>& other) {
    if (this == &other) {
        return *this;
    }

    T* new_data = copy(other, other._capacity);
    _capacity = other._capacity;
    _size = other._size;

    delete[] data;
    data = new_data;
    return *this;
}

template<class T>
Stack<T>::~Stack() {
    delete[] data;
}

template<class T>
T* Stack<T>::copy(const Stack<T>& other, size_t new_capacity) {
    T* new_data = new T[new_capacity];

    for (size_t i = 0; i < other._size; i++) {
        new_data[i] = other.data[i];
    }

    return new_data;
}

template<class T>
void Stack<T>::expand(size_t new_capacity) {
    T* new_data = copy(*this, new_capacity);

    _capacity = new_capacity;
    delete[] data;
    data = new_data;
}

template<class T>
void Stack<T>::push(const T& new_element) {
    if (_size == _capacity) {
        expand(_capacity * 2);
    }

    data[_size++] = new_element;
}

template<class T>
T Stack<T>::pop() {
    if (_size == 0) {
        throw std::underflow_error("Stack Underflow Exception");
    }

    return data[--_size];
}

template<class T>
T& Stack<T>::top() {
    if (_size == 0) {
        throw std::out_of_range("Empty Stack Exception");
    }

    return data[_size - 1];
}

template<class T>
const T& Stack<T>::top() const {
    if (_size == 0) {
        throw std::out_of_range("Empty Stack Exception");
    }

    return data[_size - 1];
}

template<class T>
size_t Stack<T>::size() const {
    return _size;
}

template<class T>
bool Stack<T>::is_empty() const {
    return (_size == 0);
}

#endif
