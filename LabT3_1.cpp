#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

// List of keywords (simple subset)
vector<string> keywords =
{
    "int", "float", "if", "else", "for", "while", "return", "void"
};

// List of operators
string operators = "+-*/%=";

// Check if word is a keyword
bool isKeyword(string word)
{
    for (string k : keywords)
    {
        if (k == word)
            return true;
    }
    return false;
}

// Check if valid identifier
bool isValidIdentifier(string s)
{
    if (s.empty()) return false;
    // First character must be alphabet or underscore
    if (!isalpha(s[0]) && s[0] != '_') return false;
    // Rest can be alpha, digit or underscore
    for (int i = 1; i < (int)s.size(); i++)
    {
        if (!isalnum(s[i]) && s[i] != '_')
            return false;
    }
    return true;
}

int main()
{
    ifstream file("task3.txt");
    if (!file)
    {
        cout << "Cannot open file.\n";
        return 1;
    }

    string line;
    while (getline(file, line))
    {
        string token = "";
        for (int i = 0; i < (int)line.size(); i++)
        {
            char c = line[i];

            // If operator
            if (operators.find(c) != string::npos)
            {
                cout << "Operator: " << c << endl;
            }
            // If letter, digit or underscore, build token
            else if (isalnum(c) || c == '_')
            {
                token += c;
            }
            // If whitespace or symbol, then check token and reset
            else
            {
                if (!token.empty())
                {
                    if (isKeyword(token))
                        cout << "Keyword: " << token << endl;
                    else if (isValidIdentifier(token))
                        cout << "Valid Identifier: " << token << endl;
                    else
                        cout << "Invalid Identifier: " << token << endl;
                    token = "";
                }

                // If symbol (non-whitespace and not alnum)
                if (!isspace(c))
                {
                    cout << "Symbol: " << c << endl;
                }
            }
        }

        // Check token at end of line
        if (!token.empty())
        {
            if (isKeyword(token))
                cout << "Keyword: " << token << endl;
            else if (isValidIdentifier(token))
                cout << "Valid Identifier: " << token << endl;
            else
                cout << "Invalid Identifier: " << token << endl;
        }
    }

    file.close();
    return 0;
}
