#include <iostream>
#include "Queue.h"

using namespace std;


int main() {
    
    Queue<int> queue;

    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);
    queue.enqueue(40);
    queue.enqueue(50);

    while (!queue.is_empty()) {
        cout << queue.front() << endl;
        queue.dequeue();
    }

    return 0;
}
