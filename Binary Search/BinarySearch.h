#ifndef BINARY_SEARCH_H
#define BINARY_SEARCH_H

#include <vector>

namespace Search {

    enum Method {
        ITERATIVE,
        RECURSIVE
    };

    template<typename T>
    long long binarySearch(const T& item, const std::vector<T>& sortedItems, Method method = RECURSIVE);

    namespace helper {

        template<typename T>
        long long searchIterative(const T& item, const std::vector<T>& sortedItems, long long leftIndex, long long rightIndex) {
            while (leftIndex <= rightIndex) {
                long long middleIndex = leftIndex + (rightIndex - leftIndex) / 2;

                if (sortedItems[middleIndex] == item) {
                    return middleIndex;
                }

                if (sortedItems[middleIndex] < item) {
                    leftIndex = middleIndex + 1;
                } else {
                    rightIndex = middleIndex - 1;
                }
            }

            return -1;
        }

        template<typename T>
        long long searchRecursive(const T& item, const std::vector<T>& sortedItems, long long leftIndex, long long rightIndex) {
            if (leftIndex > rightIndex) {
                return -1;
            }

            long long middleIndex = leftIndex + (rightIndex - leftIndex) / 2;

            if (sortedItems[middleIndex] == item) {
                return middleIndex;
            }

            if (sortedItems[middleIndex] < item) {
                return searchRecursive(item, sortedItems, middleIndex + 1, rightIndex);
            }

            return searchRecursive(item, sortedItems, leftIndex, middleIndex - 1);
        }
    }

    template<typename T>
    long long binarySearch(const T& item, const std::vector<T>& sortedItems, Method method) {
        if (sortedItems.empty()) return -1;

        long long n = sortedItems.size();

        switch (method) {
            case ITERATIVE:
                return helper::searchIterative(item, sortedItems, 0, n - 1);
            case RECURSIVE:
                return helper::searchRecursive(item, sortedItems, 0, n - 1);
        }
    }
}

#endif
