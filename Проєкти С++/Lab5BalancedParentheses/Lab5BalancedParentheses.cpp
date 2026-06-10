#include <iostream>
#include <string>
#include <stack>
#include <vector>
using namespace std;

bool is_balanced(string s) 
{
    stack<char> stk;
    for (char ch : s) 
    {
        if (ch == '(') 
        {
            stk.push(ch);
        }
        else if (ch == ')') 
        {
            if (stk.empty()) 
            {
                return false;
            }
            stk.pop();
        }
    }
	return stk.empty(); 
}

int main() {
    vector<pair<string, bool>> test_cases = {
        {"()", true},           // збалансовано
        {"(())", true},         // вкладені дужки
        {"()()", true},         // послідовні пари
        {"((()))", true},       // множинні вкладення
        {"(()", false},         // не вистачає закриваючої
        {")(", false},          // неправильний порядок
        {"())", false},         // зайва закриваюча
        {"(((", false}          // тільки відкриваючі
    };

    cout << "Перевірка збалансованості дужок:\n" << endl;

    for (const auto& test : test_cases) {
        string input = test.first;
        bool expected = test.second;
        bool result = is_balanced(input);

        cout << "\"" << input << "\" -> " << (result ? "true" : "false");
        cout << " (очікується: " << (expected ? "true" : "false") << ")";

        if (result == expected) {
            cout << " ✓" << endl;
        }
        else {
            cout << " ✗" << endl;
        }
    }

    return 0;
}
