#ifndef DEQUE_H
#define DEQUE_H

#include <stdexcept>

template<class T>
class Deque {
private:
    T* data;
    size_t _capacity, _size;
    size_t first, last;

    void expand(size_t new_capacity);

public:
    Deque(size_t capacity = 10);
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
Deque<T>::Deque(size_t capacity)
:_capacity(capacity), _size(0), first(0), last(_capacity - 1) {
    data = new T[_capacity];
}

template<class T>
Deque<T>::Deque(const Deque<T>& other)
:_capacity(other._capacity), _size(other._size), first(0) {
    last = (_size == 0)? _capacity - 1 : _size - 1;
    data = new T[_capacity];

    for (size_t i = 0; i < _size; i++) {
        data[i] = other.data[(other.first + i) % other._capacity];
    }
}

template<class T>
Deque<T>& Deque<T>::operator=(const Deque<T>& other) {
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
Deque<T>::~Deque() {
    delete[] data;
}

template<class T>
void Deque<T>::enqueue_front(const T& new_element) {
    if (_size == _capacity) {
        expand(_capacity * 2);
    }

    first = (first - 1 + _capacity) % _capacity;
    data[first] = new_element;
    _size++;
}

template<class T>
void Deque<T>::expand(size_t new_capacity) {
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
void Deque<T>::enqueue_back(const T& new_element) {
    if (_size == _capacity) {
        expand(_capacity * 2);
    }

    last = (last + 1) % _capacity;
    data[last] = new_element;
    _size++;
}

template<class T>
T Deque<T>::dequeue_front() {
    if (_size == 0) {
        throw std::underflow_error("Deque Underflow Exception");
    }

    size_t previous_first = first;
    first = (first + 1) % _capacity;
    _size--;
    return data[previous_first];
}

template<class T>
T Deque<T>::dequeue_back() {
    if (_size == 0) {
        throw std::underflow_error("Deque Underflow Exception");
    }
    
    size_t previous_last = last;
    last = (last - 1 + _capacity) % _capacity;
    _size--;
    return data[previous_last];
}

template<class T>
T& Deque<T>::front() {
    if (_size == 0) {
        throw std::out_of_range("Empty Deque Exception");
    }

    return data[first];
}

template<class T>
const T& Deque<T>::front() const {
    if (_size == 0) {
        throw std::out_of_range("Empty Deque Exception");
    }

    return data[first];
}

template<class T>
T& Deque<T>::back() {
    if (_size == 0) {
        throw std::out_of_range("Empty Deque Exception");
    }

    return data[last];
}

template<class T>
const T& Deque<T>::back() const {
    if (_size == 0) {
        throw std::out_of_range("Empty Deque Exception");
    }

    return data[last];
}

template<class T>
size_t Deque<T>::size() const {
    return _size;
}

template<class T>
bool Deque<T>::is_empty() const {
    return (_size == 0);
}

#endif
