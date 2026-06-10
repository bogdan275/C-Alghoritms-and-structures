
#include <iostream>
#include <string>

int CountNumbers(int& number) {
	std::string num = std::to_string(number);
	return num.length();
}

int main()
{
	while (true)
	{
		std::cout << "Enter your number: ";
		int number;
		std::cin >> number;
		std::cout << "Your number contains " << CountNumbers(number) << " digits\n";
		return 0;
	}
}



