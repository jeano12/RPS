# Laboratory Work 2 — Bitonic Sort

This project is a C++ console application for sorting integer arrays using the Bitonic Sort algorithm.

## Features

The program allows the user to choose one of three input methods:

1. Keyboard input
2. Random array generation
3. Loading an array from input.txt

After receiving the array, the program:

- displays the original array;
- sorts the array using Bitonic Sort;
- displays the sorted array;
- offers to save the original and sorted arrays to output.txt.

## Project structure

- main.cpp — console application and user menu
- bitonic_sort.cpp — implementation of Bitonic Sort
- bitonic_sort.h — declaration of the sorting function
- input.txt — input file with integers
- output.txt — result file created by the program
- test_bitonic_sort.cpp — unit tests for the sorting module

## Algorithm

Bitonic Sort builds a bitonic sequence and then recursively merges it into a sorted sequence.

The algorithm works best when the number of elements is a power of two.  
If the size is not a power of two, the array is temporarily extended with INT_MAX values.  
After sorting, the added values are removed.

## Complexity

Best case: O(n log² n)  
Worst case: O(n log² n)