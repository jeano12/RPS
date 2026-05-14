#ifndef AUTH_H
#define AUTH_H

#include <string>

bool registerUser(const std::string& login, const std::string& password);

int loginUser(const std::string& login, const std::string& password);

bool isValidCredentials(const std::string& login, const std::string& password);

#endif