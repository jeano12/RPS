#include "interface.h"
#include "auth.h"
#include "database.h"
#include "bitonic_sort.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

void printArray(const std::vector<int>& array) {
    std::cout << "[";

    for (size_t i = 0; i < array.size(); ++i) {
        std::cout << array[i];

        if (i + 1 < array.size()) {
            std::cout << ", ";
        }
    }

    std::cout << "]";
}

std::vector<int> inputArrayFromKeyboard() {
    std::vector<int> array;
    std::string line;

    std::cout << "Entrez les nombres separes par des espaces : ";
    std::cin.ignore();
    std::getline(std::cin, line);

    std::stringstream ss(line);
    int value;

    while (ss >> value) {
        array.push_back(value);
    }

    return array;
}

std::vector<int> generateRandomArray() {
    int size;
    int minValue;
    int maxValue;

    std::cout << "Taille du tableau : ";
    std::cin >> size;

    std::cout << "Valeur minimale : ";
    std::cin >> minValue;

    std::cout << "Valeur maximale : ";
    std::cin >> maxValue;

    std::vector<int> array;

    if (size <= 0 || minValue > maxValue) {
        std::cout << "Parametres incorrects." << std::endl;
        return array;
    }

    for (int i = 0; i < size; ++i) {
        int value = minValue + rand() % (maxValue - minValue + 1);
        array.push_back(value);
    }

    return array;
}

void runConsoleApplication() {
    srand(static_cast<unsigned int>(time(nullptr)));

    int currentUserId = -1;
    std::vector<int> currentArray;
    std::vector<int> sortedArray;

    bool running = true;

    while (running) {
        std::cout << std::endl;
        std::cout << "========== TP3 ==========" << std::endl;

        if (currentUserId == -1) {
            std::cout << "1. Inscription" << std::endl;
            std::cout << "2. Connexion" << std::endl;
            std::cout << "0. Quitter" << std::endl;
        }
        else {
            std::cout << "1. Entrer un tableau manuellement" << std::endl;
            std::cout << "2. Generer un tableau aleatoire" << std::endl;
            std::cout << "3. Trier le tableau" << std::endl;
            std::cout << "4. Sauvegarder le tableau" << std::endl;
            std::cout << "5. Voir mes tableaux sauvegardes" << std::endl;
            std::cout << "6. Deconnexion" << std::endl;
            std::cout << "0. Quitter" << std::endl;
        }

        std::cout << "Choix : ";

        int choice;
        std::cin >> choice;

        if (currentUserId == -1) {
            if (choice == 1) {
                std::string login;
                std::string password;

                std::cout << "Login : ";
                std::cin >> login;

                std::cout << "Mot de passe : ";
                std::cin >> password;

                if (registerUser(login, password)) {
                    std::cout << "Inscription reussie." << std::endl;
                }
                else {
                    std::cout << "Erreur : login deja utilise ou champs invalides." << std::endl;
                }
            }
            else if (choice == 2) {
                std::string login;
                std::string password;

                std::cout << "Login : ";
                std::cin >> login;

                std::cout << "Mot de passe : ";
                std::cin >> password;

                int userId = loginUser(login, password);

                if (userId != -1) {
                    currentUserId = userId;
                    std::cout << "Connexion reussie." << std::endl;
                }
                else {
                    std::cout << "Erreur : login ou mot de passe incorrect." << std::endl;
                }
            }
            else if (choice == 0) {
                running = false;
            }
            else {
                std::cout << "Choix invalide." << std::endl;
            }
        }
        else {
            if (choice == 1) {
                currentArray = inputArrayFromKeyboard();
                sortedArray.clear();

                std::cout << "Tableau saisi : ";
                printArray(currentArray);
                std::cout << std::endl;
            }
            else if (choice == 2) {
                currentArray = generateRandomArray();
                sortedArray.clear();

                std::cout << "Tableau genere : ";
                printArray(currentArray);
                std::cout << std::endl;
            }
            else if (choice == 3) {
                if (currentArray.empty()) {
                    std::cout << "Erreur : aucun tableau a trier." << std::endl;
                }
                else {
                    sortedArray = bitonicSort(currentArray);

                    std::cout << "Tableau original : ";
                    printArray(currentArray);
                    std::cout << std::endl;

                    std::cout << "Tableau trie : ";
                    printArray(sortedArray);
                    std::cout << std::endl;
                }
            }
            else if (choice == 4) {
                if (currentArray.empty() || sortedArray.empty()) {
                    std::cout << "Erreur : il faut d'abord saisir/generer puis trier un tableau." << std::endl;
                }
                else {
                    if (saveArray(currentUserId, currentArray, sortedArray)) {
                        std::cout << "Tableau sauvegarde avec succes." << std::endl;
                    }
                    else {
                        std::cout << "Erreur pendant la sauvegarde." << std::endl;
                    }
                }
            }
            else if (choice == 5) {
                std::vector<SavedArray> arrays = getSavedArrays(currentUserId);

                if (arrays.empty()) {
                    std::cout << "Aucun tableau sauvegarde." << std::endl;
                }
                else {
                    for (const SavedArray& item : arrays) {
                        std::cout << "ID : " << item.id << std::endl;
                        std::cout << "Original : " << item.originalArray << std::endl;
                        std::cout << "Trie : " << item.sortedArray << std::endl;
                        std::cout << "Date : " << item.createdAt << std::endl;
                        std::cout << "------------------------" << std::endl;
                    }
                }
            }
            else if (choice == 6) {
                currentUserId = -1;
                currentArray.clear();
                sortedArray.clear();
                std::cout << "Deconnexion reussie." << std::endl;
            }
            else if (choice == 0) {
                running = false;
            }
            else {
                std::cout << "Choix invalide." << std::endl;
            }
        }
    }
}