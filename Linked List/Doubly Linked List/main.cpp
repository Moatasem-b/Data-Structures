#include <iostream>
#include "LinkedList.h"

using namespace std;

int main() {

    LinkedList<int> list;

    list.push_front(10);    // 10
    list.push_back(30);     // 10, 30
    list.insert_at(1, 20);  // 10, 20, 30
    list.push_back(40);     // 10, 20, 30, 40
    list.push_back(50);     // 10, 20, 30, 40, 50

    list.print();

    cout << "---------------------" << endl;
    cout << "at index(1): " << list.at(1) << endl;
    cout << "at index(3): " << list.at(3) << endl;
    cout << "---------------------" << endl;

    list.pop_front();                   // 20, 30, 40, 50
    list.pop_back();                    // 20, 30, 40
    list.remove_at(list.size() - 2);    // 20, 40

    list.print();

    return 0;
}
