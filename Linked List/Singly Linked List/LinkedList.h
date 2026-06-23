#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <iostream>
#include <stdexcept>

template<class T>
class Node {
public:
    T element;
    Node<T>* next;

    Node(const T& element)
    :element(element), next(nullptr) {}
};

template<class T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    size_t _size;

    void copy(const LinkedList<T>& other);
    void clear();
    
public:
    LinkedList();
    LinkedList(const LinkedList<T>& other);
    LinkedList<T>& operator=(const LinkedList<T>& other);
    ~LinkedList();

    void push_front(const T& new_element);
    void push_back(const T& new_element);
    void insert_at(size_t index, const T& new_element);
    T pop_front();
    T pop_back();
    T remove_at(size_t index);

    T& front();
    const T& front() const;
    T& back();
    const T& back() const;
    T& at(size_t index);
    const T& at(size_t index) const;

    bool contains(const T& element) const;
    size_t size() const;
    bool is_empty() const;
    void print() const;
};

template<class T>
LinkedList<T>::LinkedList()
: head(nullptr), tail(nullptr), _size(0) {}

template<class T>
LinkedList<T>::LinkedList(const LinkedList<T>& other)
: head(nullptr), tail(nullptr), _size(0) {
    copy(other);
}

template<class T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList<T>& other) {
    if (this == &other) {
        return *this;
    }

    clear();
    copy(other);

    return *this;
}

template<class T>
LinkedList<T>::~LinkedList() {
    clear();
}

template<class T>
void LinkedList<T>::copy(const LinkedList<T>& other) {
    Node<T>* current = other.head;

    while (current != nullptr) {
        Node<T>* new_node = new Node<T>(current->element);
        
        if (head == nullptr) {
            head = new_node;
        } else {
            tail->next = new_node;
        }
        
        tail = new_node;
        current = current->next;
        _size++;
    }
}

template<class T>
void LinkedList<T>::clear() {
    Node<T>* current = nullptr;

    while (head != nullptr) {
        current = head;
        head = head->next;
        delete current;
    }

    head = tail = nullptr;
    _size = 0;
}

template<class T>
void LinkedList<T>::push_front(const T& new_element) {
    Node<T>* new_node = new Node<T>(new_element);

    if (head == nullptr) {
        head = tail = new_node;
    } else {
        new_node->next = head;
        head = new_node;
    }

    _size++;
}

template<class T>
void LinkedList<T>::push_back(const T& new_element) {
    Node<T>* new_node = new Node<T>(new_element);

    if (head == nullptr) {
        head = tail = new_node;
    } else {
        tail->next = new_node;
        tail = new_node;
    }

    _size++;
}

template<class T>
void LinkedList<T>::insert_at(size_t index, const T& new_element) {
    if (index > _size) {
        throw std::out_of_range("Index Out Of Range");
    }

    if (index == 0) {
        push_front(new_element);
        return;
    } else if (index == _size) {
        push_back(new_element);
        return;
    }

    Node<T>* new_node = new Node<T>(new_element);
    Node<T>* previous = head;

    for (size_t i = 0; i < index - 1; i++) {
        previous = previous->next;
    }

    new_node->next = previous->next;
    previous->next = new_node;
    _size++;
}

template<class T>
T LinkedList<T>::pop_front() {
    if (_size == 0) {
        throw std::out_of_range("Index Out Of Range");
    }

    Node<T>* current = head;
    head = head->next;

    if (head == nullptr) {
        tail = nullptr;
    }
    
    T removed_element = current->element;
    delete current;
    _size--;
    return removed_element;
}

template<class T>
T LinkedList<T>::pop_back() {
    if (_size == 0) {
        throw std::out_of_range("Index Out Of Range");
    }

    if (_size == 1) {
        return pop_front();
    }

    Node<T>* previous = head;

    while (previous->next != tail) {
        previous = previous->next;
    }

    T removed_element = tail->element;
    delete tail;
    tail = previous;
    previous->next = nullptr;
    _size--;
    return removed_element;
}

// template<class T>
// T LinkedList<T>::pop_back() {
//     if (_size == 0) {
//         throw std::out_of_range("Index Out Of Range");
//     }

//     Node<T>* previous = nullptr;
//     Node<T>* current = head;

//     while (current->next != nullptr) {
//         previous = current;
//         current = current->next;
//     }

//     tail = previous;

//     if (tail == nullptr) {
//         head = nullptr;
//     } else {
//         previous->next = nullptr;
//     }

//     T removed_element = current->element;
//     delete current;
//     _size--;
//     return removed_element;
// }

template<class T>
T LinkedList<T>::remove_at(size_t index) {
    if (index >= _size) {
        throw std::out_of_range("Index Out Of Range");
    }

    if (index == 0) {
        return pop_front();
    } else if (index == _size - 1) {
        return pop_back();
    }

    Node<T>* previous = nullptr;
    Node<T>* current = head;

    for (size_t i = 0; i < index; i++) {
        previous = current;
        current = current->next;
    }

    previous->next = current->next;
    T removed_element = current->element;
    delete current;
    _size--;
    return removed_element;
}

// template<class T>
// T LinkedList<T>::remove_at(size_t index) {
//     if (index >= _size) {
//         throw std::out_of_range("Index Out Of Range");
//     }

//     Node<T>* current = head;

//     if (index == 0) {
//         head = head->next;

//         if (_size == 1) {
//             tail = nullptr;
//         }
//     } else {
//         Node<T>* previous = nullptr;

//         for (size_t i = 0; i < index; i++) {
//             previous = current;
//             current = current->next;
//         }

//         previous->next = current->next;

//         if (index == _size - 1) {
//             tail = previous;
//         }
//     }

//     T removed_element = current->value;
//     delete current;
//     _size--;
//     return removed_element;
// }

template<class T>
T& LinkedList<T>::front() {
    if (_size == 0) {
        throw std::out_of_range("Index Out Of Range");
    }

    return head->element;
}

template<class T>
const T& LinkedList<T>::front() const {
    if (_size == 0) {
        throw std::out_of_range("Index Out Of Range");
    }

    return head->element;
}

template<class T>
T& LinkedList<T>::back() {
    if (_size == 0) {
        throw std::out_of_range("Index Out Of Range");
    }

    return tail->element;
}

template<class T>
const T& LinkedList<T>::back() const {
    if (_size == 0) {
        throw std::out_of_range("Index Out Of Range");
    }

    return tail->element;
}

template<class T>
T& LinkedList<T>::at(size_t index) {
    if (index >= _size) {
        throw std::out_of_range("Index Out Of Range");
    }

    Node<T>* current = head;

    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }

    return current->element;
}

template<class T>
const T& LinkedList<T>::at(size_t index) const {
    if (index >= _size) {
        throw std::out_of_range("Index Out Of Range");
    }

    Node<T>* current = head;

    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }

    return current->element;
}

template<class T>
bool LinkedList<T>::contains(const T& element) const {
    Node<T>* current = head;

    while (current != nullptr) {
        if (current->element == element) {
            return true;
        }

        current = current->next;
    }

    return false;
}

template<class T>
size_t LinkedList<T>::size() const {
    return _size;
}

template<class T>
bool LinkedList<T>::is_empty() const {
    return (_size == 0);
}

template<class T>
void LinkedList<T>::print() const {
    Node<T>* current = head;

    std::cout << "[" << std::endl;

    while (current != nullptr) {
        std::cout << current->element << "," << std::endl;
        current = current->next;
    }

    std::cout << "]" << std::endl;
}

#endif
