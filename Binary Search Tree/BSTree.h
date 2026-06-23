#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>

enum Order {
    PRE_ORDER,
    IN_ORDER,
    POST_ORDER
};

template<class T>
class Node {
public:
    T element;
    Node<T>* left;
    Node<T>* right;

    Node(const T& element)
    : element(element), left(nullptr), right(nullptr) {}
};

template<class T>
class BSTree {
private:
    Node<T>* _root;
    size_t _size;

    Node<T>* find_node(const T& element);
    Node<T>* find_parent(const T& element);
    Node<T>* find_min(Node<T>* node);
    void traverse_pre_order(Node<T>* node);
    void traverse_in_order(Node<T>* node);
    void traverse_post_order(Node<T>* node);
    void clear(Node<T>* node);

public:
    BSTree();
    ~BSTree();

    bool insert(const T& new_element);
    T remove(const T& element);
    bool contains(const T& element);
    size_t size();
    bool is_empty();
    void traverse(Order order);
    void clear();
};

template<class T>
BSTree<T>::BSTree()
: _root(nullptr), _size(0) {}

template<class T>
BSTree<T>::~BSTree() {
    clear();
}

template<class T>
bool BSTree<T>::insert(const T& new_element) {
    Node<T>* new_node = new Node<T>(new_element);

    if (_root == nullptr) {
        _root = new_node;
    } else {
        Node<T>* parent = _root;

        while (true) {
            if (new_element == parent->element) {

                delete new_node;
                return false;

            } else if (new_element < parent->element) {

                if (parent->left == nullptr) {
                    parent->left = new_node;
                    break;
                } else {
                    parent = parent->left;
                }

            } else {

                if (parent->right == nullptr) {
                    parent->right = new_node;
                    break;
                } else {
                    parent = parent->right;
                }

            }
        }
    }

    _size++;
    return true;
}

template<class T>
T BSTree<T>::remove(const T& element) {
    Node<T>* node_to_remove = find_node(element);

    if (node_to_remove == nullptr) {
        throw std::runtime_error("Element Not Found");
    }

    if (node_to_remove->left == nullptr && node_to_remove->right == nullptr) {

        if (node_to_remove == _root) {
            _root = nullptr;
        } else {
            Node<T>* parent = find_parent(element);

            if (parent->left == node_to_remove) {
                parent->left = nullptr;
            } else {
                parent->right = nullptr;
            }
        }

        delete node_to_remove;

    } else if (node_to_remove->left == nullptr && node_to_remove->right != nullptr) {

        if (node_to_remove == _root) {
            _root = node_to_remove->right;
        } else {
            Node<T>* parent = find_parent(element);

            if (parent->left == node_to_remove) {
                parent->left = node_to_remove->right;
            } else {
                parent->right = node_to_remove->right;
            }
        }

        delete node_to_remove;

    } else if (node_to_remove->left != nullptr && node_to_remove->right == nullptr) {

        if (node_to_remove == _root) {
            _root = node_to_remove->left;
        } else {
            Node<T>* parent = find_parent(element);

            if (parent->left == node_to_remove) {
                parent->left = node_to_remove->left;
            } else {
                parent->right = node_to_remove->left;
            }
        }

        delete node_to_remove;

    } else {

        Node<T>* min_node = find_min(node_to_remove->right);
        Node<T>* min_parent = find_parent(min_node->element);
        node_to_remove->element = min_node->element;

        if (min_parent == node_to_remove) {
            node_to_remove->right = min_node->right;
        } else {
            min_parent->left = min_node->right;
        }

        delete min_node;

    }

    _size--;
    return element;
}

template<class T>
Node<T>* BSTree<T>::find_node(const T& element) {
    Node<T>* current = _root;
    
    while (current != nullptr) {
        if (current->element == element) {
            return current;
        } else if (element < current->element) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return nullptr;
}

template<class T>
Node<T>* BSTree<T>::find_parent(const T& element) {
    Node<T>* parent = nullptr;
    Node<T>* child = _root;

    while (child != nullptr && child->element != element) {
        parent = child;

        if (element < child->element) {
            child = child->left;
        } else {
            child = child->right;
        }
    }

    return parent;
}

template<class T>
Node<T>* BSTree<T>::find_min(Node<T>* node) {
    Node<T>* min = node;

    while (min->left != nullptr) {
        min = min->left;
    }

    return min;
}

template<class T>
bool BSTree<T>::contains(const T& element) {
    return (find_node(element) != nullptr);
}

template<class T>
size_t BSTree<T>::size() {
    return _size;
}

template<class T>
bool BSTree<T>::is_empty() {
    return (_size == 0);
}

template<class T>
void BSTree<T>::traverse(Order order) {
    switch (order) {
        case PRE_ORDER:
            traverse_pre_order(_root);
        break;
        case IN_ORDER:
            traverse_in_order(_root);
        break;
        case POST_ORDER:
            traverse_post_order(_root);
        break;
    }
}

template<class T>
void BSTree<T>::traverse_pre_order(Node<T>* node) {
    size_t count = 0;

    if (node != nullptr) {
        std::cout << node->element << ", ";
        traverse_pre_order(node->left);
        traverse_pre_order(node->right);
    }
}

template<class T>
void BSTree<T>::traverse_in_order(Node<T>* node) {
    if (node != nullptr) {
        traverse_in_order(node->left);
        std::cout << node->element << ", ";
        traverse_in_order(node->right);
    }
}

template<class T>
void BSTree<T>::traverse_post_order(Node<T>* node) {
    if (node != nullptr) {
        traverse_post_order(node->left);
        traverse_post_order(node->right);
        std::cout << node->element << ", ";
    }
}

template<class T>
void BSTree<T>::clear() {
    clear(_root);
    _root = nullptr;
}

template<class T>
void BSTree<T>::clear(Node<T>* node) {
    if (node != nullptr) {
        clear(node->left);
        clear(node->right);
        delete node;
    }
}

#endif
