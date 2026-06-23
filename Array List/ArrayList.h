#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H

#include <iostream>
#include <stdexcept>

template<class T>
class ArrayList {
private:
    T* data;
    size_t _capacity, _size;

    T* copy(const ArrayList<T>& other, size_t new_capacity);
    void expand(size_t new_capacity);

public:
    ArrayList(size_t capacity = 10);
    ArrayList(const ArrayList<T>& other);
    ArrayList<T>& operator=(const ArrayList<T>& other);
    ~ArrayList();

    void push_back(const T& new_element);
    void insert_at(size_t index, const T& new_element);
    T pop_back();
    T remove_at(size_t index);

    T& front();
    const T& front() const;
    T& back();
    const T& back() const;
    T& at(size_t index);
    const T& at(size_t index) const;

    bool contains(const T& element) const;
    size_t capacity() const;
    size_t size() const;
    bool is_empty() const;
    void print() const;
};

template<class T>
ArrayList<T>::ArrayList(size_t capacity)
: _capacity(capacity), _size(0) {
    data = new T[_capacity];
}

template<class T>
ArrayList<T>::ArrayList(const ArrayList<T>& other)
: _capacity(other._capacity), _size(other._size) {
    data = copy(other, other._capacity);
}

template<class T>
ArrayList<T>& ArrayList<T>::operator=(const ArrayList<T>& other) {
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
ArrayList<T>::~ArrayList() {
    delete[] data;
}

template<class T>
T* ArrayList<T>::copy(const ArrayList<T>& other, size_t new_capacity) {
    T* new_data = new T[new_capacity];

    for (size_t i = 0; i < other._size; i++) {
        new_data[i] = other.data[i];
    }

    return new_data;
}

template<class T>
void ArrayList<T>::expand(size_t new_capacity) {
    T* new_data = copy(*this, new_capacity);

    _capacity = new_capacity;
    delete[] data;
    data = new_data;
}

template<class T>
void ArrayList<T>::push_back(const T& new_element) {
    if (_size == _capacity) {
        expand(_capacity * 2);
    }

    data[_size++] = new_element;
}

template<class T>
void ArrayList<T>::insert_at(size_t index, const T& new_element) {
    if (index > _size) {
        throw std::out_of_range("Index Out Of Range");
    }

    if (_size == _capacity) {
        expand(_capacity * 2);
    }

    for (size_t i = _size; i > index; i--) {
        data[i] = data[i - 1];
    }

    data[index] = new_element;
    _size++;
}

template<class T>
T ArrayList<T>::pop_back() {
    if (_size == 0) {
        throw std::out_of_range("Index Out Of Range");
    }

    return data[--_size];
}

template<class T>
T ArrayList<T>::remove_at(size_t index) {
    if (index >= _size) {
        throw std::out_of_range("Index Out Of Range");
    }

    T removed_element = data[index];

    for (size_t i = index + 1; i < _size; i++) {
        data[i - 1] = data[i];
    }

    _size--;
    return removed_element;
}

template<class T>
T& ArrayList<T>::front() {
    if (_size == 0) {
        throw std::out_of_range("Index Out Of Range");
    }

    return data[0];
}

template<class T>
const T& ArrayList<T>::front() const {
    if (_size == 0) {
        throw std::out_of_range("Index Out Of Range");
    }

    return data[0];
}

template<class T>
T& ArrayList<T>::back() {
    if (_size == 0) {
        throw std::out_of_range("Index Out Of Range");
    }

    return data[_size - 1];
}

template<class T>
const T& ArrayList<T>::back() const {
    if (_size == 0) {
        throw std::out_of_range("Index Out Of Range");
    }

    return data[_size - 1];
}

template<class T>
T& ArrayList<T>::at(size_t index) {
    if (index >= _size) {
        throw std::out_of_range("Index Out Of Range");
    }

    return data[index];
}

template<class T>
const T& ArrayList<T>::at(size_t index) const {
    if (index >= _size) {
        throw std::out_of_range("Index Out Of Range");
    }

    return data[index];
}

template<class T>
bool ArrayList<T>::contains(const T& element) const {
    for (size_t i = 0; i < _size; i++) {
        if (data[i] == element) {
            return true;
        }
    }

    return false;
}

template<class T>
size_t ArrayList<T>::capacity() const {
    return _capacity;
}

template<class T>
size_t ArrayList<T>::size() const {
    return _size;
}

template<class T>
bool ArrayList<T>::is_empty() const {
    return (_size == 0);
}

template<class T>
void ArrayList<T>::print() const {
    std::cout << "[" << std::endl;

    for (size_t i = 0; i < _size; i++) {
        std::cout << data[i] << "," << std::endl;
    }

    std::cout << "]" << std::endl;
}

#endif
