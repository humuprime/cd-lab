#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

using namespace std;

// Function to Check keyword
bool isKeyword(string word) {
    string keywords[] = {"int", "return", "float", "double", "char", "void"};
    for (string k : keywords) {
        if (word == k)
            return true;
    }
    return false;
}

int main() {
    string myText;

    // Open file
    ifstream MyReadFile("abc.txt");

    if (!MyReadFile.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    cout << "----- File Content -----\n\n";

    // Print file content
    while (getline(MyReadFile, myText)) {
        cout << myText << endl;
    }

    // Reset file pointer to beginning
    MyReadFile.clear();
    MyReadFile.seekg(0);

    cout << "\n----- Identified Tokens -----\n\n";

    char ch;
    string token = "";

    while (MyReadFile.get(ch)) {
        if (isalnum(ch)) {
            token += ch;
        } else {
            // Process token
            if (!token.empty()) {
                if (isKeyword(token)) {
                    cout << token << " --> Keyword" << endl;
                } else if (isdigit(token[0])) {
                    cout << token << " --> Number" << endl;
                } else {
                    cout << token << " --> Identifier" << endl;
                }
                token = "";
            }

            // Operators
            if (ch == '=' || ch == '+' || ch == '-' || ch == '*' || ch == '/') {
                cout << ch << " --> Operator" << endl;
            }
            // Symbols
            else if (ch == ';' || ch == '{' || ch == '}' || ch == '(' || ch == ')') {
                cout << ch << " --> Symbol" << endl;
            }
            // String literal
            else if (ch == '"') {
                string str = "";
                while (MyReadFile.get(ch) && ch != '"') {
                    str += ch;
                }
                cout << "\"" << str << "\"" << " --> String Literal" << endl;
            }
        }
    }

    // Process last token if exists
    if (!token.empty()) {
        if (isKeyword(token)) {
            cout << token << " --> Keyword" << endl;
        } else if (isdigit(token[0])) {
            cout << token << " --> Number" << endl;
        } else {
            cout << token << " --> Identifier" << endl;
        }
    }

    MyReadFile.close();
    return 0;
}
