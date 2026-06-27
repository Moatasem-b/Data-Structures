#include <iostream>
#include <vector>
#include <string>
#include <cassert>
#include "BinarySearch.h"

using namespace std;

const string RESET   = "\033[0m";
const string GREEN   = "\033[32m";
const string YELLOW  = "\033[33m";
const string CYAN    = "\033[36m";
const string PINK    = "\033[95m";
const string RED     = "\033[31m";

template<typename T>
void printVector(const vector<T>& items) {
    cout << "[";
    for (size_t i = 0; i < items.size(); i++) {
        cout << items[i];
        if (i < items.size() - 1) cout << ", ";
    }
    cout << "]";
}

template<typename T>
void runTestCase(const string& name, const T& target, const vector<T>& items, long long expectedIndex, Search::Method method) {
    cout << "Running: " << YELLOW << name << RESET;

    if (method == Search::Method::ITERATIVE) {
        cout << " (" << CYAN << "ITERATIVE" << RESET << ")" << endl;
    } else {
        cout << " (" << PINK << "RECURSIVE" << RESET << ")" << endl;
    }

    cout << "  Vector: ";
    printVector(items);
    cout << "\n  Target: " << target << "\n";

    long long foundIndex = Search::binarySearch(target, items, method);
    
    bool passed = false;

    if (expectedIndex == -1) {
        passed = (foundIndex == -1);
    } else {
        passed = (foundIndex != -1 && items[foundIndex] == target);
    }

    if (passed) {
        cout << "  Result: " << GREEN << "Found at index " << foundIndex << " (Expected matches target)" << RESET << "\n";
        cout << GREEN << "  Test Case Passed\n" << RESET << endl;
    } else {
        cout << "  Result: " << RED << "Found at index " << foundIndex << " (Expected index mismatch)" << RESET << "\n";
        cout << RED << "  Test Case Failed\n" << RESET << endl;
        assert(false);
    }
}

void runAllTests() {
    cout << "========================================" << endl;
    cout << "    RUNNING BINARY SEARCH TEST CASES    " << endl;
    cout << "========================================\n" << endl;

    vector<Search::Method> methods = {Search::Method::ITERATIVE, Search::Method::RECURSIVE};

    for (Search::Method method : methods) {
        
        // Test Case 1: Empty Vector
        runTestCase<int>("Empty Vector", 5, {}, -1, method);

        // Test Case 2: Single Element Vector (Target Exists)
        runTestCase<int>("Single Element (Target Exists)", 10, {10}, 0, method);

        // Test Case 3: Single Element Vector (Target smaller)
        runTestCase<int>("Single Element (Target Smaller)", 5, {10}, -1, method);

        // Test Case 4: Single Element Vector (Target larger)
        runTestCase<int>("Single Element (Target Larger)", 20, {10}, -1, method);

        vector<int> standardVec = {10, 20, 30, 40, 50};

        // Test Case 5: Target Smaller Than Smallest Element
        runTestCase<int>("Target Smaller Than Smallest", 5, standardVec, -1, method);

        // Test Case 6: Target Larger Than Largest Element
        runTestCase<int>("Target Larger Than Largest", 55, standardVec, -1, method);

        // Test Case 7: Target Falls In Between Elements
        runTestCase<int>("Target Falls Between Elements", 25, standardVec, -1, method);

        // Test Case 8: Absolute Boundaries (First Element)
        runTestCase<int>("Boundary Check (First Element)", 10, standardVec, 0, method);

        // Test Case 9: Absolute Boundaries (Last Element)
        runTestCase<int>("Boundary Check (Last Element)", 50, standardVec, 4, method);

        // Test Case 10: Even vs Odd Vector Sizes
        runTestCase<int>("Odd Vector Size (Perfect Center)", 5, {1, 3, 5, 7, 9}, 2, method);
        runTestCase<int>("Even Vector Size", 7, {1, 3, 5, 7, 9, 11}, 3, method);

        // Test Case 11: Vector containing duplicate values
        // Note: For duplicates, any matching index is valid
        runTestCase<int>("Vector with Duplicates", 20, {10, 20, 20, 20, 30}, 2, method);

        // Test Case 12: Verifying Template Flexibility with a different data type (string)
        runTestCase<string>("Template Test (strings)", "cherry", {"apple", "banana", "cherry", "dragonfruit"}, 2, method);
    }

    cout << "========================================" << endl;
    cout << GREEN << "     ALL TESTS COMPLETED SUCCESSFULLY     " << RESET << endl;
    cout << "========================================" << endl;
}

int main() {

    runAllTests();

    return 0;
}
