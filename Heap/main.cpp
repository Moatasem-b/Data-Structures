#include <iostream>
#include "Heap.h"

using namespace std;

int main() {

    Heap<int, greater<>> heap;

    heap.push(10);
    heap.push(15);
    heap.push(14);
    heap.push(9);
    heap.push(30);
    heap.push(6);
    heap.push(16);

    while (!heap.is_empty()) {
        cout << heap.top();
        heap.pop();

        if (!heap.is_empty()) {
            cout << ", ";
        }
    }
    cout << endl;

    return 0;
}
