#include <iostream>
#include "Deque.h"

using namespace std;

int main() {

    Deque<int> deque;

    deque.enqueue_front(20);
    deque.enqueue_front(10);
    deque.enqueue_back(30);
    deque.enqueue_back(40);
    deque.enqueue_back(50);

    while (!deque.is_empty()) {
        cout << deque.front() << endl;
        deque.dequeue_front();
    }

    return 0;
}
