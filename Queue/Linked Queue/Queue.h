#ifndef QUEUE_H
#define QUEUE_H

#include "../../Linked List/Singly Linked List/LinkedList.h"

template<class T>
class Queue {
private:
    LinkedList<T> data;
public:
    Queue();
    Queue(const Queue<T>& other);
    Queue<T>& operator=(const Queue<T>& other);
    ~Queue();

    void enqueue(const T& new_element);
    T dequeue();
    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    size_t size() const;
    bool is_empty() const;
};

template<class T>
Queue<T>::Queue() {}

template<class T>
Queue<T>::Queue(const Queue<T>& other)
: data(other.data) {}

template<class T>
Queue<T>& Queue<T>::operator=(const Queue<T>& other) {
    if (this != &other) {
        data = other.data;
    }

    return *this;
}

template<class T>
Queue<T>::~Queue() {}

template<class T>
void Queue<T>::enqueue(const T& new_element) {
    data.push_back(new_element);
}

template<class T>
T Queue<T>::dequeue() {
    if (data.is_empty()) {
        throw std::underflow_error("Queue Underflow Exception");
    }

    return data.pop_front();
}

template<class T>
T& Queue<T>::front() {
    if (data.is_empty()) {
        throw std::out_of_range("Empty Queue Exception");
    }

    return data.front();
}

template<class T>
const T& Queue<T>::front() const {
    if (data.is_empty()) {
        throw std::out_of_range("Empty Queue Exception");
    }

    return data.front();
}

template<class T>
T& Queue<T>::back() {
    if (data.is_empty()) {
        throw std::out_of_range("Empty Queue Exception");
    }

    return data.back();
}

template<class T>
const T& Queue<T>::back() const {
    if (data.is_empty()) {
        throw std::out_of_range("Empty Queue Exception");
    }

    return data.back();
}

template<class T>
size_t Queue<T>::size() const {
    return data.size();
}

template<class T>
bool Queue<T>::is_empty() const {
    return data.is_empty();
}

#endif
