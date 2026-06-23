#include <iostream>
#include "LinkedList.h"

using namespace std;

int main() {
    LinkedList<int> list;

    list.push_front(10);        // 10
    list.push_back(30);         // 10, 30
    list.insert_at(1, 20);      // 10, 20, 30
    list.insert_at(3, 40);      // 10, 20, 30, 40
    list.push_back(50);         // 10, 20, 30, 40, 50
    list.insert_at(0, 0);       // 0, 10, 20, 30, 40, 50

    list.print();

    cout << "---------------------------" << endl;
    cout << boolalpha;
    cout << "is empty: " << list.is_empty() << endl;
    cout << "size: " << list.size() << endl;

    cout << "at index(3): " << list.at(3) << endl;
    cout << "front: " << list.front() << endl;
    cout << "back: " << list.back() << endl;

    cout << "contains (30): " << list.contains(30) << endl;
    cout << "contains (100): " << list.contains(100) << endl;
    cout << "---------------------------" << endl;

    list.pop_front();                   // 10, 20, 30, 40, 50
    list.pop_back();                    // 10, 20, 30, 40
    list.remove_at(list.size() - 2);    // 10, 20, 40

    list.print();

    return 0;
}
