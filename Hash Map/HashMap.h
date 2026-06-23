#ifndef HASH_MAP_H
#define HASH_MAP_H

#include <list>
#include <functional>
#include <stdexcept>
#include <iostream>

template<class K, class V>
class HashMap {
private:
    using Bucket = std::list<std::pair<K, V>>;

    Bucket* hash_table;
    std::hash<K> _hash;
    size_t _capacity, _size;
    double max_load;

    Bucket* copy(const HashMap& other, size_t new_capacity);
    void expand(size_t new_capacity);

public:
    HashMap(size_t capacity = 10);
    HashMap(const HashMap& other);
    HashMap<K, V>& operator=(const HashMap& other);
    ~HashMap();

    bool insert(const K& key, const V& value);
    bool remove(const K& key);
    V& at(const K& key);
    const V& at(const K& key) const;

    bool contains(const K& key) const;
    size_t capacity() const;
    size_t size() const;
    void print() const;
};

template<class K, class V>
HashMap<K, V>::HashMap(size_t capacity)
: _capacity(capacity), _size(0), max_load(0.75) {
    hash_table = new Bucket[_capacity];
}

template<class K, class V>
HashMap<K, V>::HashMap(const HashMap& other)
: _capacity(other._capacity), _size(other._size), max_load(0.75) {
    hash_table = copy(other, other._capacity);
}

template<class K, class V>
HashMap<K, V>& HashMap<K, V>::operator=(const HashMap& other) {
    if (this == &other) {
        return *this;
    }

    Bucket* new_hash_table = copy(other, other._capacity);
    _capacity = other._capacity;
    _size = other._size;

    delete[] hash_table;
    hash_table = new_hash_table;
    return *this;
}

template<class K, class V>
HashMap<K, V>::~HashMap() {
    delete[] hash_table;
}

template<class K, class V>
typename HashMap<K, V>::Bucket* HashMap<K, V>::copy(const HashMap& other, size_t new_capacity) {
    Bucket* new_hash_table = new Bucket[new_capacity];

    for (size_t i = 0; i < other._capacity; i++) {
        for (const auto& pair : other.hash_table[i]) {
            size_t hashed_key = _hash(pair.first) % new_capacity;
            std::pair<K, V> new_pair(pair.first, pair.second);
            new_hash_table[hashed_key].push_back(new_pair);
        }
    }

    return new_hash_table;
}

template<class K, class V>
void HashMap<K, V>::expand(size_t new_capacity) {
    Bucket* new_hash_table = copy(*this, new_capacity);

    _capacity = new_capacity;
    delete[] hash_table;
    hash_table = new_hash_table;
}

template<class K, class V>
bool HashMap<K, V>::insert(const K& key, const V& value) {
    if (max_load <= (double)_size / _capacity) {
        expand(_capacity * 2);
    }

    size_t hashed_key = _hash(key) % _capacity;

    for (auto& pair : hash_table[hashed_key]) {
        if (pair.first == key) {
            pair.second = value;
            return false;
        }
    }

    std::pair<K, V> new_pair(key, value);
    hash_table[hashed_key].push_back(new_pair);
    _size++;
    return true;
}

template<class K, class V>
bool HashMap<K, V>::remove(const K& key) {
    size_t hashed_key = _hash(key) % _capacity;
    auto& bucket = hash_table[hashed_key];

    for (auto pair = bucket.begin(); pair != bucket.end(); pair++) {
        if (pair->first == key) {
            pair = bucket.erase(pair);
            _size--;
            return true;
        }
    }

    return false;
}

template<class K, class V>
V& HashMap<K, V>::at(const K& key) {
    size_t hashed_key = _hash(key) % _capacity;

    for (auto& pair : hash_table[hashed_key]) {
        if (pair.first == key) return pair.second;
    }

    throw std::runtime_error("Key Doesn't Exist");
}

template<class K, class V>
const V& HashMap<K, V>::at(const K& key) const {
    size_t hashed_key = _hash(key) % _capacity;

    for (auto& pair : hash_table[hashed_key]) {
        if (pair.first == key) return pair.second;
    }

    throw std::runtime_error("Key Doesn't Exist");
}

template<class K, class V>
bool HashMap<K, V>::contains(const K& key) const {
    size_t hashed_key = _hash(key) % _capacity;

    for (const auto& pair : hash_table[hashed_key]) {
        if (pair.first == key) return true;
    }

    return false;
}

template<class K, class V>
size_t HashMap<K, V>::capacity() const {
    return _capacity;
}

template<class K, class V>
size_t HashMap<K, V>::size() const {
    return _size;
}

template<class K, class V>
void HashMap<K, V>::print() const {
    std::cout << "{" << std::endl;

    for (size_t i = 0; i < _capacity; i++) {
        for (const auto& pair : hash_table[i]) {
            std::cout << pair.first << " : " << pair.second << "," << std::endl;
        }
    }

    std::cout << "}" << std::endl;
}

#endif
