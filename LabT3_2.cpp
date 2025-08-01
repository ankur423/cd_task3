#include <iostream>
#include <fstream>
#include <cctype>
using namespace std;

bool isDelimiter(char ch) {
    return ch == ';' || ch == ',' || ch == '(' || ch == ')' || ch == '{' || ch == '}';
}

bool isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%' || ch == '=';
}

bool isValidIdentifier(string s) {
    if (!(isalpha(s[0]) || s[0] == '_')) return false;
    for (int i = 1; i < s.length(); i++) {
        if (!(isalnum(s[i]) || s[i] == '_')) return false;
    }
    return true;
}

bool isInteger(string s) {
    for (char ch : s) {
        if (!isdigit(ch)) return false;
    }
    return true;
}

bool isRealNumber(string s) {
    bool point = false;
    for (char ch : s) {
        if (ch == '.') {
            if (point) return false; // multiple dots
            point = true;
        } else if (!isdigit(ch)) {
            return false;
        }
    }
    return point;
}

int main() {
    ifstream file("task3.txt");
    string line;

    if (!file) {
        cout << "File not found!" << endl;
        return 1;
    }

    while (getline(file, line)) {
        string word = "";
        for (int i = 0; i < line.length(); i++) {
            char ch = line[i];

            if (isspace(ch) || isDelimiter(ch) || isOperator(ch)) {
                if (!word.empty()) {
                    if (isInteger(word))
                        cout << "Integer: " << word << endl;
                    else if (isRealNumber(word))
                        cout << "Real number: " << word << endl;
                    else if (isValidIdentifier(word))
                        cout << "Identifier: " << word << endl;
                    else
                        cout << "Invalid token: " << word << endl;

                    word = "";
                }

                if (isDelimiter(ch))
                    cout << "Delimiter: " << ch << endl;
                else if (isOperator(ch))
                    cout << "Operator: " << ch << endl;
            } else {
                word += ch;
            }
        }

        if (!word.empty()) {
            if (isInteger(word))
                cout << "Integer: " << word << endl;
            else if (isRealNumber(word))
                cout << "Real number: " << word << endl;
            else if (isValidIdentifier(word))
                cout << "Identifier: " << word << endl;
            else
                cout << "Invalid token: " << word << endl;
        }
    }

    file.close();
    return 0;
}

