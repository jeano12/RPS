#pragma once
#ifndef INTERFACE_H
#define INTERFACE_H

#include <vector>

void runConsoleApplication();

std::vector<int> inputArrayFromKeyboard();

std::vector<int> generateRandomArray();

void printArray(const std::vector<int>& array);

#endif