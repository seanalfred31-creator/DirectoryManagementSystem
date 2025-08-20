#include <iostream>
#include <direct.h>
#include <windows.h>
#include <string>
#include <limits>

using namespace std;

const int MAX_PATH_LENGTH = 256;
const string INVALID_CHARS = "\\/:*?\"<>|";

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int promptSingleDigit(int min, int max) {
    string input;
    while (true) {
        cout << "Enter a number (" << min << " to " << max << "): ";
        getline(cin, input);
        if (input.length() == 1 && isdigit(input[0])) {
            int value = input[0] - '0';
            if (value >= min && value <= max)
                return value;
        }
        cout << "Invalid input. Please enter a digit between " << min << " and " << max << ".\n";
    }
}

bool isValidFolderName(const string& name) {
    return !name.empty() && name.find_first_of(INVALID_CHARS) == string::npos;
}

string getCurrentDirectory() {
    char buffer[MAX_PATH_LENGTH];
    _getcwd(buffer, sizeof(buffer));
    return string(buffer);
}

void displayAllFiles() {
    WIN32_FIND_DATA fileData;
    HANDLE hFind = FindFirstFile("*", &fileData);
    bool hasFiles = false;

    cout << "\n--- Files in Current Directory ---\n";

    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            string fileName = fileData.cFileName;
            if (fileName != "." && fileName != "..") {
                cout << " - " << fileName << endl;
                hasFiles = true;
            }
        } while (FindNextFile(hFind, &fileData));
        FindClose(hFind);
    }

    if (!hasFiles)
        cout << "No files found.\n";
}

void displayFilesByExtension() {
    string extension;
    cout << "Enter extension (e.g., .txt): ";
    getline(cin, extension);

    WIN32_FIND_DATA fileData;
    HANDLE hFind = FindFirstFile(("*" + extension).c_str(), &fileData);
    bool hasMatches = false;

    if (hFind != INVALID_HANDLE_VALUE) {
        cout << "\n--- Matching Files ---\n";
        do {
            cout << " - " << fileData.cFileName << endl;
            hasMatches = true;
        } while (FindNextFile(hFind, &fileData));
        FindClose(hFind);
    }

    if (!hasMatches)
        cout << "No files match this extension.\n";
}

void displayFilesByPattern() {
    string pattern;
    cout << "Enter pattern (e.g., data*.*): ";
    getline(cin, pattern);

    WIN32_FIND_DATA fileData;
    HANDLE hFind = FindFirstFile(pattern.c_str(), &fileData);
    bool hasMatches = false;

    if (hFind != INVALID_HANDLE_VALUE) {
        cout << "\n--- Matching Files ---\n";
        do {
            cout << " - " << fileData.cFileName << endl;
            hasMatches = true;
        } while (FindNextFile(hFind, &fileData));
        FindClose(hFind);
    }

    if (!hasMatches)
        cout << "No files matched your pattern.\n";
}

void createNewDirectory() {
    string folderName;
    cout << "Enter new folder name: ";
    getline(cin, folderName);

    if (!isValidFolderName(folderName)) {
        cout << "Invalid folder name. Avoid characters: " << INVALID_CHARS << "\n";
        return;
    }

    if (_mkdir(folderName.c_str()) == 0)
        cout << "Folder created successfully.\n";
    else
        cout << "Error: Folder may already exist or cannot be created.\n";
}

void changeWorkingDirectory() {
    cout << "\n=== Change Directory ===\n";
    cout << "[1] Parent Directory\n";
    cout << "[2] Root Directory (C:\\)\n";
    cout << "[3] Custom Path\n";

    int choice = promptSingleDigit(1, 3);
    char buffer[MAX_PATH_LENGTH];
    string targetPath;

    switch (choice) {
        case 1:
            if (_chdir("..") == 0) {
                _getcwd(buffer, sizeof(buffer));
                cout << "Moved to parent directory: " << buffer << "\n";
            } else {
                cout << "Error: Unable to move to parent directory.\n";
            }
            break;
        case 2:
            if (_chdir("C:\\") == 0) {
                _getcwd(buffer, sizeof(buffer));
                cout << "Moved to root directory: " << buffer << "\n";
            } else {
                cout << "Error: Unable to move to root directory.\n";
            }
            break;
        case 3:
            cout << "Enter full path: ";
            getline(cin, targetPath);
            if (_chdir(targetPath.c_str()) == 0) {
                _getcwd(buffer, sizeof(buffer));
                cout << "Changed to: " << buffer << "\n";
            } else {
                cout << "Error: Invalid or inaccessible path.\n";
            }
            break;
    }
}

void showFileListingMenu() {
    cout << "\n=== File Listing Menu ===\n";
    cout << "[1] List All Files\n";
    cout << "[2] List by Extension\n";
    cout << "[3] List by Pattern\n";

    int choice = promptSingleDigit(1, 3);

    switch (choice) {
        case 1: displayAllFiles(); break;
        case 2: displayFilesByExtension(); break;
        case 3: displayFilesByPattern(); break;
    }
}

void showMainMenu() {
    while (true) {
        cout << "\n=== Directory Management System ===\n";
        cout << "[1] List Files\n";
        cout << "[2] Create Directory\n";
        cout << "[3] Change Directory\n";
        cout << "[4] Exit\n";

        int choice = promptSingleDigit(1, 4);

        switch (choice) {
            case 1: showFileListingMenu(); break;
            case 2: createNewDirectory(); break;
            case 3: changeWorkingDirectory(); break;
            case 4:
                cout << "Exiting... Thank you for using the system.\n";
                return;
        }
    }
}

int main() {
    showMainMenu();
    return 0;
}


