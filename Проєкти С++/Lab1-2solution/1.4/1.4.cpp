#include <iostream>

int main()
{
    while (true) {
        std::cout << "enter temperature in C!\n";
        float C = 0;
        std::cin >> C;
        float F = (C * 9.5) + 32;
        float K = C + 273.15;
        std::cout << "F: " << F << "\n";
        std::cout << "K; " << K << "\n";
    }
    return 0;
}

