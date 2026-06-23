#include <iostream>
#include "ArrayList.h"

using namespace std;

int main() {
    ArrayList<int> array;

    array.push_back(10);     // 10
    array.insert_at(1, 30);  // 10, 30
    array.push_back(40);     // 10, 30, 40
    array.insert_at(1, 20);  // 10, 20, 30, 40
    array.push_back(50);     // 10, 20, 30, 40, 50
    array.insert_at(0, 0);   // 0, 10, 20, 30, 40, 50

    array.print();
    
    cout << "-----------------------" << endl;
    cout << "front: " << array.front() << endl;
    cout << "back: " << array.back() << endl;
    cout << "at index (3): " << array.at(3) << endl;

    cout << "capacity: " << array.capacity() << endl;
    cout << "size: " << array.size() << endl;
    cout << "is empty: " << boolalpha << array.is_empty() << endl;

    cout << "contains (30): " << array.contains(30) << endl;
    cout << "contains (100): " << array.contains(100) << endl;
    cout << "-----------------------" << endl;

    array.remove_at(0);  // 10, 20, 30, 40, 50
    array.remove_at(2);  // 10, 20, 40, 50
    array.pop_back();    // 10, 20, 40
    array.remove_at(2);  // 10, 20

    array.print();

    return 0;
}
