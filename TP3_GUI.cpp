#include <windows.h>

#include "auth.h"
#include "database.h"
#include "bitonic_sort.h"

#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <ctime>

using namespace std;

#define ID_LOGIN_EDIT 101
#define ID_PASSWORD_EDIT 102
#define ID_REGISTER_BUTTON 103
#define ID_LOGIN_BUTTON 104

#define ID_ARRAY_EDIT 201
#define ID_GENERATE_BUTTON 202
#define ID_SORT_BUTTON 203
#define ID_SAVE_BUTTON 204
#define ID_SHOW_BUTTON 205
#define ID_LOGOUT_BUTTON 206

#define ID_RESULT_EDIT 301
#define ID_STATUS_LABEL 302

HWND loginEdit;
HWND passwordEdit;
HWND arrayEdit;
HWND resultEdit;
HWND statusLabel;

int currentUserId = -1;
vector<int> currentArray;
vector<int> sortedArray;

string getText(HWND hwnd) {
    char buffer[4096];
    GetWindowTextA(hwnd, buffer, sizeof(buffer));
    return string(buffer);
}

void setText(HWND hwnd, const string& text) {
    SetWindowTextA(hwnd, text.c_str());
}

vector<int> parseArrayFromInput(const string& text) {
    vector<int> array;
    stringstream ss(text);
    int value;

    while (ss >> value) {
        array.push_back(value);
    }

    return array;
}

string vectorToDisplayString(const vector<int>& array) {
    stringstream ss;

    for (size_t i = 0; i < array.size(); ++i) {
        ss << array[i];

        if (i + 1 < array.size()) {
            ss << " ";
        }
    }

    return ss.str();
}

void updateStatus(const string& message) {
    setText(statusLabel, message);
}

void registerButtonClick() {
    string login = getText(loginEdit);
    string password = getText(passwordEdit);

    if (registerUser(login, password)) {
        updateStatus("Inscription reussie.");
    }
    else {
        updateStatus("Erreur : login deja utilise ou champs vides.");
    }
}

void loginButtonClick() {
    string login = getText(loginEdit);
    string password = getText(passwordEdit);

    int userId = loginUser(login, password);

    if (userId != -1) {
        currentUserId = userId;
        updateStatus("Connexion reussie.");
    }
    else {
        updateStatus("Erreur : login ou mot de passe incorrect.");
    }
}

void generateButtonClick() {
    currentArray.clear();
    sortedArray.clear();

    int size = 10;

    for (int i = 0; i < size; ++i) {
        int value = rand() % 100;
        currentArray.push_back(value);
    }

    setText(arrayEdit, vectorToDisplayString(currentArray));
    setText(resultEdit, "Tableau genere : " + vectorToDisplayString(currentArray));

    updateStatus("Tableau aleatoire genere.");
}

void sortButtonClick() {
    string input = getText(arrayEdit);

    currentArray = parseArrayFromInput(input);

    if (currentArray.empty()) {
        updateStatus("Erreur : entrez un tableau valide, par exemple : 5 3 8 1 2");
        return;
    }

    sortedArray = bitonicSort(currentArray);

    string result;
    result += "Tableau original : ";
    result += vectorToDisplayString(currentArray);
    result += "\r\n";

    result += "Tableau trie : ";
    result += vectorToDisplayString(sortedArray);

    setText(resultEdit, result);
    updateStatus("Tri effectue avec succes.");
}

void saveButtonClick() {
    if (currentUserId == -1) {
        updateStatus("Erreur : connectez-vous d'abord.");
        return;
    }

    if (currentArray.empty() || sortedArray.empty()) {
        updateStatus("Erreur : il faut d'abord saisir/generer puis trier un tableau.");
        return;
    }

    if (saveArray(currentUserId, currentArray, sortedArray)) {
        updateStatus("Tableau sauvegarde avec succes.");
    }
    else {
        updateStatus("Erreur pendant la sauvegarde.");
    }
}

void showSavedArraysClick() {
    if (currentUserId == -1) {
        updateStatus("Erreur : connectez-vous d'abord.");
        return;
    }

    vector<SavedArray> arrays = getSavedArrays(currentUserId);

    if (arrays.empty()) {
        setText(resultEdit, "Aucun tableau sauvegarde.");
        updateStatus("Aucune donnee trouvee.");
        return;
    }

    string result;

    for (const SavedArray& item : arrays) {
        result += "ID : " + to_string(item.id) + "\r\n";
        result += "Original : " + item.originalArray + "\r\n";
        result += "Trie : " + item.sortedArray + "\r\n";
        result += "Date : " + item.createdAt + "\r\n";
        result += "-----------------------------\r\n";
    }

    setText(resultEdit, result);
    updateStatus("Tableaux sauvegardes affiches.");
}

void logoutButtonClick() {
    currentUserId = -1;
    currentArray.clear();
    sortedArray.clear();

    setText(loginEdit, "");
    setText(passwordEdit, "");
    setText(arrayEdit, "");
    setText(resultEdit, "");

    updateStatus("Deconnexion reussie.");
}

LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_REGISTER_BUTTON:
            registerButtonClick();
            break;

        case ID_LOGIN_BUTTON:
            loginButtonClick();
            break;

        case ID_GENERATE_BUTTON:
            generateButtonClick();
            break;

        case ID_SORT_BUTTON:
            sortButtonClick();
            break;

        case ID_SAVE_BUTTON:
            saveButtonClick();
            break;

        case ID_SHOW_BUTTON:
            showSavedArraysClick();
            break;

        case ID_LOGOUT_BUTTON:
            logoutButtonClick();
            break;
        }
        break;

    case WM_DESTROY:
        closeDatabase();
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcA(hwnd, message, wParam, lParam);
    }

    return 0;
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    if (!initializeDatabase("tp3_gui.db")) {
        MessageBoxA(nullptr, "Erreur : impossible d'initialiser la base de donnees.", "Erreur", MB_OK | MB_ICONERROR);
        return 1;
    }

    HINSTANCE hInstance = GetModuleHandleA(nullptr);

    const char CLASS_NAME[] = "TP3_GUI_WINDOW";

    WNDCLASSA windowClass = {};
    windowClass.lpfnWndProc = WindowProcedure;
    windowClass.hInstance = hInstance;
    windowClass.lpszClassName = CLASS_NAME;
    windowClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassA(&windowClass);

    HWND hwnd = CreateWindowExA(
        0,
        CLASS_NAME,
        "TP3 - Interface graphique",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        760,
        560,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (hwnd == nullptr) {
        return 1;
    }

    CreateWindowA("STATIC", "Login :", WS_VISIBLE | WS_CHILD,
        20, 20, 100, 25, hwnd, nullptr, hInstance, nullptr);

    loginEdit = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER,
        130, 20, 200, 25, hwnd, (HMENU)ID_LOGIN_EDIT, hInstance, nullptr);

    CreateWindowA("STATIC", "Mot de passe :", WS_VISIBLE | WS_CHILD,
        20, 55, 100, 25, hwnd, nullptr, hInstance, nullptr);

    passwordEdit = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_PASSWORD,
        130, 55, 200, 25, hwnd, (HMENU)ID_PASSWORD_EDIT, hInstance, nullptr);

    CreateWindowA("BUTTON", "Inscription", WS_VISIBLE | WS_CHILD,
        350, 20, 120, 30, hwnd, (HMENU)ID_REGISTER_BUTTON, hInstance, nullptr);

    CreateWindowA("BUTTON", "Connexion", WS_VISIBLE | WS_CHILD,
        480, 20, 120, 30, hwnd, (HMENU)ID_LOGIN_BUTTON, hInstance, nullptr);

    CreateWindowA("BUTTON", "Deconnexion", WS_VISIBLE | WS_CHILD,
        610, 20, 120, 30, hwnd, (HMENU)ID_LOGOUT_BUTTON, hInstance, nullptr);

    CreateWindowA("STATIC", "Tableau, nombres separes par espaces :", WS_VISIBLE | WS_CHILD,
        20, 105, 300, 25, hwnd, nullptr, hInstance, nullptr);

    arrayEdit = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER,
        20, 135, 710, 30, hwnd, (HMENU)ID_ARRAY_EDIT, hInstance, nullptr);

    CreateWindowA("BUTTON", "Generer", WS_VISIBLE | WS_CHILD,
        20, 180, 120, 35, hwnd, (HMENU)ID_GENERATE_BUTTON, hInstance, nullptr);

    CreateWindowA("BUTTON", "Trier", WS_VISIBLE | WS_CHILD,
        150, 180, 120, 35, hwnd, (HMENU)ID_SORT_BUTTON, hInstance, nullptr);

    CreateWindowA("BUTTON", "Sauvegarder", WS_VISIBLE | WS_CHILD,
        280, 180, 130, 35, hwnd, (HMENU)ID_SAVE_BUTTON, hInstance, nullptr);

    CreateWindowA("BUTTON", "Voir sauvegardes", WS_VISIBLE | WS_CHILD,
        420, 180, 160, 35, hwnd, (HMENU)ID_SHOW_BUTTON, hInstance, nullptr);

    CreateWindowA("STATIC", "Resultat :", WS_VISIBLE | WS_CHILD,
        20, 235, 100, 25, hwnd, nullptr, hInstance, nullptr);

    resultEdit = CreateWindowA(
        "EDIT",
        "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL,
        20,
        265,
        710,
        190,
        hwnd,
        (HMENU)ID_RESULT_EDIT,
        hInstance,
        nullptr
    );

    statusLabel = CreateWindowA("STATIC", "Statut : en attente.", WS_VISIBLE | WS_CHILD,
        20, 470, 710, 25, hwnd, (HMENU)ID_STATUS_LABEL, hInstance, nullptr);

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg = {};

    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return 0;
}