#ifndef STACK_H
#define STACK_H

#include "../../Linked List/Singly Linked List/LinkedList.h"

template<class T>
class Stack {
private:
    LinkedList<T> data;
public:
    Stack();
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
Stack<T>::Stack() {}

template<class T>
Stack<T>::Stack(const Stack<T>& other)
: data(other.data) {}

template<class T>
Stack<T>& Stack<T>::operator=(const Stack<T>& other) {
    if (this != &other) {
        data = other.data;
    }

    return *this;
}

template<class T>
Stack<T>::~Stack() {}

template<class T>
void Stack<T>::push(const T& new_element) {
    data.push_front(new_element);
}

template<class T>
T Stack<T>::pop() {
    if (data.is_empty()) {
        throw std::underflow_error("Stack Underflow Exception");
    }

    return data.pop_front();
}

template<class T>
T& Stack<T>::top() {
    if (data.is_empty()) {
        throw std::out_of_range("Empty Stack Exception");
    }

    return data.front();
}

template<class T>
const T& Stack<T>::top() const {
    if (data.is_empty()) {
        throw std::out_of_range("Empty Stack Exception");
    }

    return data.front();
}

template<class T>
size_t Stack<T>::size() const {
    return data.size();
}

template<class T>
bool Stack<T>::is_empty() const {
    return data.is_empty();
}

#endif
