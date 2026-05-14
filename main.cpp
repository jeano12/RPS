#include "tests.h"

#include <iostream>

int main() {
    std::cout << "========== TP3 TESTS ==========" << std::endl;

    runBitonicSortTests();
    runDatabaseTests();
    runIntegrationTests();

    std::cout << "All TP3 tests passed successfully!" << std::endl;

    return 0;
}