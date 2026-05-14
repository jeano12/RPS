#include "auth.h"
#include "database.h"

bool isValidCredentials(const std::string& login, const std::string& password) {
    return !login.empty() && !password.empty();
}

bool registerUser(const std::string& login, const std::string& password) {
    if (!isValidCredentials(login, password)) {
        return false;
    }

    return addUser(login, password);
}

int loginUser(const std::string& login, const std::string& password) {
    if (!isValidCredentials(login, password)) {
        return -1;
    }

    return getUserId(login, password);
}