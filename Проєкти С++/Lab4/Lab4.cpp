#include <iostream>
#include <cmath>
using namespace std;

template <typename T1, typename T2>
T1 power(T1 base, T2 exp) {
    return pow(base, exp);
}

int main() {
    // Для цілих чисел
    int intBase;
    int intExp;
    cout << "Enter number: ";
    cin >> intBase;
    cout << "enter pow: ";
    cin >> intExp;
    cout << "result (int): " << power(intBase, intExp) << endl;

    // Для дробових чисел
    double doubleBase;
    int doubleExp;
    cout << "\nEnter number: ";
    cin >> doubleBase;
    cout << "enter pow: ";
    cin >> doubleExp;
    cout << "result (double): " << power(doubleBase, doubleExp) << endl;

    return 0;
}