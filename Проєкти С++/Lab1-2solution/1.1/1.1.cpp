

#include <iostream>

double Factorial(int n)
{
	double result = 1;
	for (int i = 2; i <= n; i++)
	{
		result *= i;
	}
	return result;
}

int main()
{
	while (true) {
		std::cout << "Enter your number\n";
		int number;
		std::cin >> number;
		std::cout << "Factorial of your number is " << Factorial(number) << "\n";
	}
	return 0;
}
