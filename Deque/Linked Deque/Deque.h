#ifndef DEQUE_H
#define DEQUE_H

#include "../../Linked List/Doubly Linked List/LinkedList.h"

template<class T>
class Deque {
private:
    LinkedList<T> data;
public:
    Deque();
    Deque(const Deque<T>& other);
    Deque<T>& operator=(const Deque<T>& other);
    ~Deque();

    void enqueue_front(const T& new_element);
    void enqueue_back(const T& new_element);
    T dequeue_front();
    T dequeue_back();
    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    size_t size() const;
    bool is_empty() const;
};

template<class T>
Deque<T>::Deque() {}

template<class T>
Deque<T>::Deque(const Deque<T>& other)
:data(other.data) {}

template<class T>
Deque<T>& Deque<T>::operator=(const Deque<T>& other) {
    if (this != &other) {
        data = other.data;
    }

    return *this;
}

template<class T>
Deque<T>::~Deque() {}

template<class T>
void Deque<T>::enqueue_front(const T& new_element) {
    data.push_front(new_element);
}

template<class T>
void Deque<T>::enqueue_back(const T& new_element) {
    data.push_back(new_element);
}

template<class T>
T Deque<T>::dequeue_front() {
    if (data.is_empty()) {
        throw std::underflow_error("Deque Underflow Exception");
    }

    return data.pop_front();
}

template<class T>
T Deque<T>::dequeue_back() {
    if (data.is_empty()) {
        throw std::underflow_error("Deque Underflow Exception");
    }

    return data.pop_back();
}

template<class T>
T& Deque<T>::front() {
    if (data.is_empty()) {
        throw std::out_of_range("Empty Deque Exception");
    }

    return data.front();
}

template<class T>
const T& Deque<T>::front() const {
    if (data.is_empty()) {
        throw std::out_of_range("Empty Deque Exception");
    }

    return data.front();
}

template<class T>
T& Deque<T>::back() {
    if (data.is_empty()) {
        throw std::out_of_range("Empty Deque Exception");
    }

    return data.back();
}

template<class T>
const T& Deque<T>::back() const {
    if (data.is_empty()) {
        throw std::out_of_range("Empty Deque Exception");
    }

    return data.back();
}

template<class T>
size_t Deque<T>::size() const {
    return data.size();
}

template<class T>
bool Deque<T>::is_empty() const {
    return data.is_empty();
}

#endif
