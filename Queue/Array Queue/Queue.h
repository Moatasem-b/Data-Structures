#ifndef QUEUE_H
#define QUEUE_H

#include <stdexcept>

template<class T>
class Queue {
private:
    T* data;
    size_t _capacity, _size;
    size_t first, last;

    void expand(size_t new_capacity);

public:
    Queue(size_t capacity = 10);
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
Queue<T>::Queue(size_t capacity)
: _capacity(capacity), _size(0), first(0), last(_capacity - 1) {
    data = new T[_capacity];
}

template<class T>
Queue<T>::Queue(const Queue<T>& other)
: _capacity(other._capacity), _size(other._size), first(0) {
    last = (_size == 0)? _capacity - 1 : _size - 1;
    data = new T[_capacity];

    for (size_t i = 0; i < _size; i++) {
        data[i] = other.data[(other.first + i) % other._capacity];
    }
}

template<class T>
Queue<T>& Queue<T>::operator=(const Queue<T>& other) {
    if (this == &other) {
        return *this;
    }

    _capacity = other._capacity;
    _size = other._size;
    first = 0;
    last = (_size == 0)? _capacity - 1 : _size - 1;
    T* new_data = new T[_capacity];

    for (size_t i = 0; i < _size; i++) {
        new_data[i] = other.data[(other.first + i) % other._capacity];
    }

    delete[] data;
    data = new_data;
    return *this;
}

template<class T>
Queue<T>::~Queue() {
    delete[] data;
}

template<class T>
void Queue<T>::expand(size_t new_capacity) {
    T* new_data = new T[new_capacity];

    for (size_t i = 0; i < _size; i++) {
        new_data[i] = data[(first + i) % _capacity];
    }

    _capacity = new_capacity;
    first = 0;
    last = _size - 1;
    delete[] data;
    data = new_data;
}

template<class T>
void Queue<T>::enqueue(const T& new_element) {
    if (_size == _capacity) {
        expand(_capacity * 2);
    }

    last = (last + 1) % _capacity;
    data[last] = new_element;
    _size++;
}

template<class T>
T Queue<T>::dequeue() {
    if (_size == 0) {
        throw std::underflow_error("Queue Underflow Exception");
    }

    size_t previous_first = first;
    first = (first + 1) % _capacity;
    _size--;

    return data[previous_first];
}

template<class T>
T& Queue<T>::front() {
    if (_size == 0) {
        throw std::out_of_range("Empty Queue Exception");
    }

    return data[first];
}

template<class T>
const T& Queue<T>::front() const {
    if (_size == 0) {
        throw std::out_of_range("Empty Queue Exception");
    }

    return data[first];
}

template<class T>
T& Queue<T>::back() {
    if (_size == 0) {
        throw std::out_of_range("Empty Queue Exception");
    }

    return data[last];
}

template<class T>
const T& Queue<T>::back() const {
    if (_size == 0) {
        throw std::out_of_range("Empty Queue Exception");
    }

    return data[last];
}

template<class T>
size_t Queue<T>::size() const {
    return _size;
}

template<class T>
bool Queue<T>::is_empty() const {
    return (_size == 0);
}

#endif
