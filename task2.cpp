#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Function to check if a username already exists in the file
bool isUsernameTaken(const string& username) {
    ifstream file("database.txt");
    string u, p;
    
    // Read the file word by word (username then password)
    while (file >> u >> p) {
        if (u == username) {
            return true; // Match found
        }
    }
    return false; // No match found
}

// Function to handle new user registration
void registerUser() {
    string username, password;
    
    cout << "\n--- REGISTRATION ---\n";
    cout << "Enter a new username: ";
    cin >> username;

    if (isUsernameTaken(username)) {
        cout << "Error: Username '" << username << "' already exists. Please try a different one.\n";
        return; // Exit the function early
    }

    cout << "Enter a password: ";
    cin >> password;

    // Open file in append mode so we don't overwrite existing users
    ofstream file("database.txt", ios::app);
    if (file.is_open()) {
        file << username << " " << password << "\n";
        cout << "Success: Registration complete! You can now log in.\n";
    } else {
        cout << "Error: Could not open database file.\n";
    }
}

// Function to handle user login
void loginUser() {
    string username, password;
    string u, p;
    bool loginSuccess = false;
    
    cout << "\n--- LOGIN ---\n";
    cout << "Enter your username: ";
    cin >> username;
    cout << "Enter your password: ";
    cin >> password;

    // Open file in read mode
    ifstream file("database.txt");
    if (file.is_open()) {
        while (file >> u >> p) {
            if (u == username && p == password) {
                loginSuccess = true;
                break; // Exit the loop once a match is found
            }
        }
    } else {
        cout << "Error: Could not open database file. Have you registered a user yet?\n";
        return;
    }

    if (loginSuccess) {
        cout << "Success: Login verified. Welcome back, " << username << "!\n";
    } else {
        cout << "Error: Invalid username or password.\n";
    }
}

int main() {
    int choice;
    
    cout << "====================================\n";
    cout << "    LOGIN & REGISTRATION SYSTEM     \n";
    cout << "====================================\n";
    
    while (true) {
        cout << "\n1. Register\n2. Login\n3. Exit\n";
        cout << "Select an option (1-3): ";
        cin >> choice;

        if (choice == 1) {
            registerUser();
        } 
        else if (choice == 2) {
            loginUser();
        } 
        else if (choice == 3) {
            cout << "Exiting system. Goodbye!\n";
            break;
        } 
        else {
            cout << "Invalid choice. Please enter 1, 2, or 3.\n";
        }
    }

    return 0;
}