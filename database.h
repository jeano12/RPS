#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>

struct SavedArray {
    int id;
    std::string originalArray;
    std::string sortedArray;
    std::string createdAt;
};

bool initializeDatabase(const std::string& databasePath);

void closeDatabase();

bool beginTransaction();

bool commitTransaction();

bool rollbackTransaction();

bool addUser(const std::string& login, const std::string& password);

int getUserId(const std::string& login, const std::string& password);

bool saveArray(
    int userId,
    const std::vector<int>& originalArray,
    const std::vector<int>& sortedArray
);

std::vector<SavedArray> getSavedArrays(int userId);

bool clearArrays();

std::string vectorToString(const std::vector<int>& array);

std::vector<int> stringToVector(const std::string& text);

#endif