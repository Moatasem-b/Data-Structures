#ifndef HEAP_H
#define HEAP_H

#include <functional>
#include <algorithm>
#include <stdexcept>

template<class T, class Comparator = std::less<T>>
class Heap {
private:
    T* data;
    size_t _capacity, _size;
    Comparator comparator;

    void expand(size_t new_capacity);
    void heapify_up(size_t child_index);
    void heapify_down(size_t parent_index);

public:
    Heap(size_t capacity = 10);
    Heap(const Heap& other);
    Heap& operator=(const Heap& other);
    ~Heap();

    void push(const T& new_element);
    T pop();
    T& top();
    const T& top() const;
    size_t size() const;
    bool is_empty() const;
};

template<class T, class Comparator>
Heap<T, Comparator>::Heap(size_t capacity)
: _capacity(capacity), _size(0) {
    data = new T[_capacity];
}

template<class T, class Comparator>
Heap<T, Comparator>::Heap(const Heap& other)
: _capacity(other._capacity), _size(other._size) {
    data = new T[_capacity];

    for (size_t i = 0; i < _size; i++) {
        data[i] = other.data[i];
    }
}

template<class T, class Comparator>
Heap<T, Comparator>& Heap<T, Comparator>::operator=(const Heap& other) {
    if (this == &other) {
        return *this;
    }

    _capacity = other._capacity;
    _size = other._size;
    T* new_data = new T[_capacity];

    for (size_t i = 0; i < _size; i++) {
        new_data[i] = other.data[i];
    }

    delete[] data;
    data = new_data;
    return *this;
}

template<class T, class Comparator>
Heap<T, Comparator>::~Heap() {
    delete[] data;
}

template<class T, class Comparator>
void Heap<T, Comparator>::push(const T& new_element) {
    if (_size == _capacity) {
        expand(_capacity * 2);
    }

    data[_size++] = new_element;
    heapify_up(_size - 1);
}

template<class T, class Comparator>
void Heap<T, Comparator>::expand(size_t new_capacity) {
    T* new_data = new T[new_capacity];

    for (size_t i = 0; i < _size; i++) {
        new_data[i] = data[i];
    }

    _capacity = new_capacity;
    delete[] data;
    data = new_data;
}

template<class T, class Comparator>
void Heap<T, Comparator>::heapify_up(size_t child_index) {
    if (child_index == 0) return;

    size_t parent_index = (child_index - 1) / 2;

    if (comparator(data[parent_index], data[child_index])) {
        std::swap(data[parent_index], data[child_index]);
        heapify_up(parent_index);
    }
}

template<class T, class Comparator>
T Heap<T, Comparator>::pop() {
    if (_size == 0) {
        throw std::underflow_error("Heap Underflow Exception");
    }

    T element_to_remove = data[0];
    std::swap(data[0], data[--_size]);
    heapify_down(0);
    return element_to_remove;
}

template<class T, class Comparator>
void Heap<T, Comparator>::heapify_down(size_t parent_index) {
    size_t left_child_index = (parent_index * 2) + 1;
    size_t right_child_index = (parent_index * 2) + 2;
    size_t greatest_index = parent_index;

    if (left_child_index < _size) {
        if (comparator(data[greatest_index], data[left_child_index])) {
            greatest_index = left_child_index;
        }
    }

    if (right_child_index < _size) {
        if (comparator(data[greatest_index], data[right_child_index])) {
            greatest_index = right_child_index;
        }
    }

    if (greatest_index != parent_index) {
        std::swap(data[parent_index], data[greatest_index]);
        heapify_down(greatest_index);
    }
}

template<class T, class Comparator>
T& Heap<T, Comparator>::top() {
    if (_size == 0) {
        throw std::out_of_range("Empty Heap Exception");
    }

    return data[0];
}

template<class T, class Comparator>
const T& Heap<T, Comparator>::top() const {
    if (_size == 0) {
        throw std::out_of_range("Empty Heap Exception");
    }

    return data[0];
}

template<class T, class Comparator>
size_t Heap<T, Comparator>::size() const {
    return _size;
}

template<class T, class Comparator>
bool Heap<T, Comparator>::is_empty() const {
    return (_size == 0);
}

#endif
