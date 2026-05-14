#include "bitonic_sort.h"

#include <climits>
#include <vector>

static void compareAndSwap(std::vector<int>& array, int firstIndex, int secondIndex, bool ascending) {
    if ((ascending && array[firstIndex] > array[secondIndex]) ||
        (!ascending && array[firstIndex] < array[secondIndex])) {
        int temporary = array[firstIndex];
        array[firstIndex] = array[secondIndex];
        array[secondIndex] = temporary;
    }
}

static void bitonicMerge(std::vector<int>& array, int startIndex, int elementCount, bool ascending) {
    if (elementCount > 1) {
        int halfCount = elementCount / 2;

        for (int i = startIndex; i < startIndex + halfCount; ++i) {
            compareAndSwap(array, i, i + halfCount, ascending);
        }

        bitonicMerge(array, startIndex, halfCount, ascending);
        bitonicMerge(array, startIndex + halfCount, halfCount, ascending);
    }
}

static void bitonicSortRecursive(std::vector<int>& array, int startIndex, int elementCount, bool ascending) {
    if (elementCount > 1) {
        int halfCount = elementCount / 2;

        bitonicSortRecursive(array, startIndex, halfCount, true);
        bitonicSortRecursive(array, startIndex + halfCount, halfCount, false);

        bitonicMerge(array, startIndex, elementCount, ascending);
    }
}

static int getNextPowerOfTwo(int number) {
    int power = 1;

    while (power < number) {
        power *= 2;
    }

    return power;
}

std::vector<int> bitonicSort(std::vector<int> array) {
    int originalSize = static_cast<int>(array.size());

    if (originalSize <= 1) {
        return array;
    }

    int extendedSize = getNextPowerOfTwo(originalSize);

    while (static_cast<int>(array.size()) < extendedSize) {
        array.push_back(INT_MAX);
    }

    bitonicSortRecursive(array, 0, static_cast<int>(array.size()), true);

    array.resize(originalSize);

    return array;
}