#include "bitonic_sort.h"

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

void printArray(const vector<int>& array) {
    if (array.empty()) {
        cout << "Array is empty" << endl;
        return;
    }

    for (int value : array) {
        cout << value << " ";
    }

    cout << endl;
}

vector<int> inputFromKeyboard() {
    int size;

    cout << "Enter array size: ";
    cin >> size;

    if (size < 0) {
        cout << "Incorrect size. Empty array will be used." << endl;
        return {};
    }

    vector<int> array(size);

    cout << "Enter array elements:" << endl;
    for (int i = 0; i < size; ++i) {
        cin >> array[i];
    }

    return array;
}

vector<int> generateRandomArray() {
    int size;
    int minValue;
    int maxValue;

    cout << "Enter array size: ";
    cin >> size;

    if (size < 0) {
        cout << "Incorrect size. Empty array will be used." << endl;
        return {};
    }

    cout << "Enter minimum value: ";
    cin >> minValue;

    cout << "Enter maximum value: ";
    cin >> maxValue;

    if (minValue > maxValue) {
        int temp = minValue;
        minValue = maxValue;
        maxValue = temp;
    }

    vector<int> array(size);

    srand(static_cast<unsigned int>(time(nullptr)));

    for (int i = 0; i < size; ++i) {
        array[i] = minValue + rand() % (maxValue - minValue + 1);
    }

    return array;
}

vector<int> loadFromFile(const string& fileName) {
    ifstream inputFile(fileName);
    vector<int> array;
    int value;

    if (!inputFile.is_open()) {
        cout << "Could not open file: " << fileName << endl;
        return array;
    }

    while (inputFile >> value) {
        array.push_back(value);
    }

    inputFile.close();

    return array;
}

void saveToFile(const string& fileName, const vector<int>& originalArray, const vector<int>& sortedArray) {
    ofstream outputFile(fileName);

    if (!outputFile.is_open()) {
        cout << "Could not create file: " << fileName << endl;
        return;
    }

    outputFile << "Original array: ";
    for (int value : originalArray) {
        outputFile << value << " ";
    }

    outputFile << endl;

    outputFile << "Sorted array: ";
    for (int value : sortedArray) {
        outputFile << value << " ";
    }

    outputFile << endl;

    outputFile.close();

    cout << "Result saved to file: " << fileName << endl;
}

int main() {
    vector<int> originalArray;
    int choice;

    cout << "Choose input method:" << endl;
    cout << "1. Keyboard input" << endl;
    cout << "2. Random generation" << endl;
    cout << "3. Load from file" << endl;
    cout << "Your choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        originalArray = inputFromKeyboard();
        break;

    case 2:
        originalArray = generateRandomArray();
        break;

    case 3:
        originalArray = loadFromFile("input.txt");
        break;

    default:
        cout << "Incorrect choice" << endl;
        return 1;
    }

    cout << endl;
    cout << "Original array:" << endl;
    printArray(originalArray);

    vector<int> sortedArray = bitonicSort(originalArray);

    cout << endl;
    cout << "Sorted array:" << endl;
    printArray(sortedArray);

    char saveChoice;

    cout << endl;
    cout << "Save result to file? (y/n): ";
    cin >> saveChoice;

    if (saveChoice == 'y' || saveChoice == 'Y') {
        saveToFile("output.txt", originalArray, sortedArray);
    }

    return 0;
}