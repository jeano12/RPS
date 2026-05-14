#include "bitonic_sort.h"

#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

void testUnsortedArray() {
    vector<int> array = { 5, 2, 8, 1 };
    vector<int> expected = { 1, 2, 5, 8 };

    assert(bitonicSort(array) == expected);
}

void testAlreadySortedArray() {
    vector<int> array = { 1, 2, 3, 4 };
    vector<int> expected = { 1, 2, 3, 4 };

    assert(bitonicSort(array) == expected);
}

void testReverseSortedArray() {
    vector<int> array = { 9, 7, 5, 3 };
    vector<int> expected = { 3, 5, 7, 9 };

    assert(bitonicSort(array) == expected);
}

void testArrayWithDuplicates() {
    vector<int> array = { 4, 2, 4, 1, 2 };
    vector<int> expected = { 1, 2, 2, 4, 4 };

    assert(bitonicSort(array) == expected);
}

void testArrayWithNegativeNumbers() {
    vector<int> array = { -3, 5, -1, 0, 2 };
    vector<int> expected = { -3, -1, 0, 2, 5 };

    assert(bitonicSort(array) == expected);
}

void testOneElementArray() {
    vector<int> array = { 10 };
    vector<int> expected = { 10 };

    assert(bitonicSort(array) == expected);
}

void testEmptyArray() {
    vector<int> array = {};
    vector<int> expected = {};

    assert(bitonicSort(array) == expected);
}

int main() {
    testUnsortedArray();
    testAlreadySortedArray();
    testReverseSortedArray();
    testArrayWithDuplicates();
    testArrayWithNegativeNumbers();
    testOneElementArray();
    testEmptyArray();

    cout << "All tests passed successfully!" << endl;

    return 0;
}