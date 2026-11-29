// FILE: universalcalculator
// DATE: 20261127-20261128

#include <iostream>
#include <sstream>

/*while (true)
{

	std::getline(std::cin, weight_input); // Gets the entire line the user enters
	std::stringstream wi_ss(weight_input); // Makes a stringstream, allowing weight_input to be treated as a stream (std::cin, std::cout)

	if (wi_ss >> weight_convert && wi_ss.eof()) { return weight_convert; } // If character extraction from wi_ss into weight_convert hits a number without interruption AND made it all the way through
	else { std::cout << "Please enter a valid weight: "; }
}*/

int main()
{
	std::cout << "[distance, area, volume, weight, time, temperature, energy]\n";
	std::string measurement;
	while (measurement != "distance")
	{
		std::cout << "Enter measurement: ";
		std::getline(std::cin, measurement);
	}

	std::cout << "[feet, miles, meters]\n";
	std::string source_unit;
	while (source_unit != "feet")
	{
		std::cout << "Enter source unit: ";
		std::getline(std::cin, source_unit);
	}

	std::cout << "[feet, miles, meters]\n";
	std::string target_unit;
	while (target_unit != "meters")
	{
		std::cout << "Enter target unit: ";
		std::getline(std::cin, target_unit);
	}

	std::string sourceamount_toss;
	double source_amount;
	while (true)
	{
		std::cout << "Enter source amount: ";
		std::getline(std::cin, sourceamount_toss);
		std::stringstream sourceamount_ss(sourceamount_toss);
		if (sourceamount_ss >> source_amount && sourceamount_ss.eof())
		{
			break;
		}
	}

	double target_amount;
	if (source_unit == "feet")
		if (target_unit == "meters")
			target_amount = source_amount * 0.3048;

	std::cout << "Target amount (" << target_unit << "): " << target_amount;
}