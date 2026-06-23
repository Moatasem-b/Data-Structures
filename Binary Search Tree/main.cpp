#include <iostream>
#include "BSTree.h"
using namespace std;

int main() {
    BSTree<int> tree;
    int nums[] = {100, 200, 90, 150, 125, 88, 99, 210, 220, 205, 209};

    for (int num : nums) {
        tree.insert(num);
    }

    cout << boolalpha;
    cout << "contains(100): " << tree.contains(100) << endl;
    cout << "contains(200): " << tree.contains(200) << endl;
    cout << "contains(99): " << tree.contains(99) << endl;
    cout << "contains(10): " << tree.contains(10) << endl;
    cout << "--------------------" << endl;

    tree.remove(200);

    cout << "Pre Order" << endl;
    tree.traverse(PRE_ORDER);
    cout << endl;

    cout << "\nIn Order" << endl;
    tree.traverse(IN_ORDER);
    cout << endl;

    cout << "\nPost Order" << endl;
    tree.traverse(POST_ORDER);
    cout << endl;

    return 0;
}
