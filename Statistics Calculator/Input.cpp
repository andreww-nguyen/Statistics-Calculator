#include "Input.h"

#include <iostream>
#include <algorithm>

std::string Input::inputString(const std::string& prompt, bool spaces)
{
	std::string input = "";

	std::cout << prompt;
	if (spaces)
		getline(std::cin, input);
	else
	{
		std::cin >> input;
		std::cin.clear();
		std::cin.ignore(999, '\n');
	}
	return input;
}

char Input::inputChar(const std::string& prompt, const std::string& options)
{
	char input;
	do
	{
		std::cout << prompt;
		if (!(std::cin >> input))
		{
			std::cout << "ERROR: Invalid input. Must be a character type.\n";
			std::cin.clear();
			std::cin.ignore(999, '\n');
		}
		else
		{
			bool found = false;
			for (int i = 0; i < options.length(); i++)
				if ((std::toupper(options.at(i))) == std::toupper(input))
				{
					found = true;
					break;
				}
			if (found)
			{
				std::cin.clear();
				std::cin.ignore(999, '\n');
				break;
			}
			else
				std::cout << "ERROR: Invalid input. Must be one of '" << options << "' character.\n";
		}
	} while (true);
	return std::toupper(input);
}

char Input::inputChar(const std::string& prompt, char yes, char no)
{
	char input;
	do
	{
		std::cout << prompt;
		if (!(std::cin >> input))
		{
			std::cout << "ERROR: Invalid input. Must be a character type.\n";
			std::cin.clear();
			std::cin.ignore(999, '\n');
		}
		else if (tolower(input) != tolower(yes) && tolower(input) != tolower(no))
			std::cout << "ERROR: Invalid input. Must be a '" << static_cast<char>(std::toupper(yes)) << "' or '" << static_cast<char>(std::toupper(no)) << "' character.\n";
		else
		{
			std::cin.clear();
			std::cin.ignore(999, '\n');
			break;
		}
	} while (true);
	return std::toupper(input);
}

char Input::inputChar(const std::string& prompt)
{
	char input;
	do
	{
		std::cout << prompt;
		if (!(std::cin >> input))
		{
			std::cout << "ERROR: Invalid input. Must be a character type.\n";
			std::cin.clear();
			std::cin.ignore(999, '\n');
		}
		else
			break;
	} while (true);
	std::cin.clear();
	std::cin.ignore(999, '\n');
	return std::toupper(input);
}

int Input::inputInteger(const std::string& prompt)
{
	int input;
	do
	{
		std::cout << prompt;
		if (!(std::cin >> input))
		{
			std::cout << "ERROR: Invalid input. Must be an integer type.\n";
			std::cin.clear();
			std::cin.ignore(999, '\n');
		}
		else
			break;
	} while (true);
	std::cin.clear();
	std::cin.ignore(999, '\n');
	return input;
}

int Input::inputInteger(const std::string& prompt, bool posNeg)
{
	int input;
	do
	{
		std::cout << prompt;
		if (!(std::cin >> input))
		{
			std::cout << "ERROR: Invalid input. Must be an integer type.\n";
			std::cin.clear();
			std::cin.ignore(999, '\n');
		}
		else if (posNeg && input <= 0)
			std::cout << "ERROR: Invalid input. Must be a positive number.\n";
		else if (!posNeg && input >= 0)
			std::cout << "ERROR: Invalid input. Must be a negative number.\n";
		else
			break;
	} while (true);
	std::cin.clear();
	std::cin.ignore(999, '\n');
	return input;
}

int Input::inputInteger(const std::string& prompt, int start, bool greater)
{
	int input;
	do
	{
		std::cout << prompt;
		if (!(std::cin >> input))
		{
			std::cout << "ERROR: Invalid input. Must be an integer type.\n";
			std::cin.clear();
			std::cin.ignore(999, '\n');
		}
		else if (greater && input < start)
			std::cout << "ERROR: Invalid input. Must be a greater than or equal to " << start << ".\n";
		else if (!greater && input > start)
			std::cout << "ERROR: Invalid input. Must be a lesser than or equal to " << start << ".\n";
		else
			break;
	} while (true);
	std::cin.clear();
	std::cin.ignore(999, '\n');
	return input;
}

int Input::inputInteger(const std::string& prompt, int startRange, int endRange)
{
	int input;
	do
	{
		std::cout << prompt;
		if (!(std::cin >> input))
		{
			std::cout << "ERROR: Invalid input. Must be an integer type.\n";
			std::cin.clear();
			std::cin.ignore(999, '\n');
		}
		else if (!(input >= std::min(startRange, endRange) && input <= std::max(startRange, endRange)))
			std::cout << "ERROR: Invalid input. Must be from " << startRange << ".." << endRange << ".\n";
		else
			break;
	} while (true);
	std::cin.clear();
	std::cin.ignore(999, '\n');
	return input;
}

double Input::inputDouble(const std::string& prompt)
{
	double input;
	do
	{
		std::cout << prompt;
		if (!(std::cin >> input))
		{
			std::cout << "ERROR: Invalid input. Must be a double type.\n";
			std::cin.clear();
			std::cin.ignore(999, '\n');
		}
		else
			break;
	} while (true);
	std::cin.clear();
	std::cin.ignore(999, '\n');
	return input;
}

double Input::inputDouble(const std::string& prompt, bool posNeg)
{
	double input;
	do
	{
		std::cout << prompt;
		if (!(std::cin >> input))
		{
			std::cout << "ERROR: Invalid input. Must be a double type.\n";
			std::cin.clear();
			std::cin.ignore(999, '\n');
		}
		else if (posNeg && input <= 0.0)
			std::cout << "ERROR: Invalid input. Must be a positive number.\n";
		else if (!posNeg && input >= 0.0)
			std::cout << "ERROR: Invalid input. Must be a negative number.\n";
		else
			break;
	} while (true);
	std::cin.clear();
	std::cin.ignore(999, '\n');
	return input;
}

double Input::inputDouble(const std::string& prompt, double start, bool posNeg)
{
	double input;
	do
	{
		std::cout << prompt;
		if (!(std::cin >> input))
		{
			std::cout << "ERROR: Invalid input. Must be a double type.\n";
			std::cin.clear();
			std::cin.ignore(999, '\n');
		}
		else if (posNeg && input <= start)
			std::cout << "ERROR: Invalid input. Must be greater than or equal to " << start << ".\n";
		else if (!posNeg && input >= start)
			std::cout << "ERROR: Invalid input. Must be lesser than or equal to " << start << ".\n";
		else
			break;
	} while (true);
	std::cin.clear();
	std::cin.ignore(999, '\n');
	return input;
}

double Input::inputDouble(const std::string& prompt, double startRange, double endRange)
{
	double input;
	do
	{
		std::cout << prompt;
		if (!(std::cin >> input))
		{
			std::cout << "ERROR: Invalid input. Must be a double type.\n";
			std::cin.clear();
			std::cin.ignore(999, '\n');
		}
		else if (!(input >= std::min(startRange, endRange) && input <= std::max(startRange, endRange)))
			std::cout << "ERROR: Invalid input. Must be from " << startRange << ".." << endRange << ".\n";
		else
			break;
	} while (true);
	std::cin.clear();
	std::cin.ignore(999, '\n');
	return input;
}